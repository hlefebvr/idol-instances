"""rruflp_Alvarez_Miranda_et_al_2015: the 216 ND-II instances, the one-hot scenario set, and, for one instance, the
first-stage costs and the scenario indicators recomputed from the raw draws."""
import heapq
import itertools
import math
import unittest

from files import COLLECTIONS, ROOT, Mps, Par, read_aux

NAME = "rruflp_Alvarez_Miranda_et_al_2015"
COLLECTION = COLLECTIONS / NAME
SOURCE = ROOT / "robust" / "generate" / NAME / "src"


def data_lines(path):
    return [line.split() for line in path.read_text().splitlines() if line and not line.startswith("#")]


def shortest_paths(n, links, length):
    adjacency = [[] for _ in range(n)]
    for (u, v), w in zip(links, length):
        adjacency[u].append((v, w))
        adjacency[v].append((u, w))
    result = []
    for s in range(n):
        dist, heap = [math.inf] * n, [(0., s)]
        dist[s] = 0.
        while heap:
            d, u = heapq.heappop(heap)
            if d > dist[u]:
                continue
            for v, w in adjacency[u]:
                if d + w < dist[v]:
                    dist[v] = d + w
                    heapq.heappush(heap, (dist[v], v))
        result.append(dist)
    return result


class RecoverableRobustFacilityLocation(unittest.TestCase):

    def test_instances(self):
        names = sorted(p.name for p in COLLECTION.iterdir() if p.is_dir())
        expected = sorted(f"ndII_t{t}_K{K}_f{f}_s3-{s3}_s4-{s4}" for t, K, f, s3, s4 in itertools.product(
            [25, 50, 75], [25, 50, 75], ["0", "0.1", "0.25", "0.5"], ["0", "1"], ["0.1", "1", "4"]))
        self.assertEqual(names, expected)
        for name in ["ndII_t25_K25_f0_s3-0_s4-0.1", "ndII_t75_K75_f0.5_s3-1_s4-4"]:
            K = int(name.split("_")[2][1:])
            set_ = Mps(COLLECTION / name / "uncertainty_sets" / "scenarios.mps")
            self.assertEqual(set_.coef["one_scenario"], {f"u_{k}": 1. for k in range(K)})
            self.assertEqual((set_.rows["one_scenario"], set_.rhs["one_scenario"]), ("E", 1.))
            self.assertEqual(set_.integer, {f"u_{k}" for k in range(K)})

    def test_costs_and_indicators(self):
        name, t, K = "ndII_t25_K25_f0.25_s3-1_s4-4", 25, 25
        rows = data_lines(SOURCE / "network.txt")
        n = int(rows[0][1])
        points = [(float(r[1]), float(r[2])) for r in rows[1:1 + n]]
        links = [(int(r[0]), int(r[1])) for r in rows[2 + n:]]
        scenarios = data_lines(SOURCE / f"scenarios_t{t}.txt")
        R0 = [int(v) for v in scenarios[0][1:]]
        R = [[int(v) for v in r[2:]] for r in scenarios[1::2]][:K]
        J = [[int(v) for v in r[2:]] for r in scenarios[2::2]][:K]
        J0 = sorted(set().union(*map(set, J)))
        sp0 = shortest_paths(n, links, [math.dist(points[u], points[v]) for u, v in links])

        folder = COLLECTION / name / "models" / "scenarios"
        mps, par = Mps(folder / "model.mps"), Par(folder / "uncertainty.par")
        second_vars, second_ctrs = read_aux(folder / "stages.aux")
        for j in J0:
            f0 = sum(sp0[i][j] for i in R0) / len(R0)
            self.assertEqual(mps.obj[f"y0_{j}"], round(1000 * f0))
            self.assertEqual(mps.obj[f"o_{j}"], round(1000 * 2 * f0))
            self.assertEqual(mps.obj[f"q_{j}"], round(1000 * 5 * f0))
            available = {f"u_{k}": 1. for k in range(K) if j in J[k]}
            self.assertEqual(par.rhs[f"avail_{j}"], available)
            self.assertEqual(par.rhs[f"keep_{j}"], available)
            self.assertEqual(par.rhs[f"penalty_{j}"], {p: -1. for p in available})
        for i in R0:
            present = {f"u_{k}": 1. for k in range(K) if i in R[k]}
            self.assertEqual(par.rhs[f"serve_{i}"], present)
            self.assertEqual(par.rhs[f"realloc_{i}"], present)
            for j in J0:
                self.assertEqual(mps.obj[f"x0_{i}_{j}"], round(1000 * sp0[i][j]))
                self.assertEqual(par.mat.get((f"realloc_{i}", f"x0_{i}_{j}"), {}), {f"u_{k}": 1. for k in range(K) if j in J[k]})
                # second-stage costs only in the scenarios where the link exists (zero when i = j)
                expected = {f"u_{k}" for k in range(K) if i in R[k] and j in J[k] and i != j}
                self.assertEqual(set(par.obj.get(f"x_{i}_{j}", {})), expected)
        first_stage = set(mps.lb) - second_vars
        self.assertEqual(first_stage, {f"y0_{j}" for j in J0} | {f"x0_{i}_{j}" for i in R0 for j in J0})
        self.assertEqual(set(mps.rows) - second_ctrs, {f"fs1_{i}_{j}" for i in R0 for j in J0} | {f"fs2_{i}" for i in R0})


if __name__ == "__main__":
    unittest.main()
