"""scheduling_Rodriguez_Ballesteros_et_al_2026: the models must carry the data of the authors' files (durations, nominal
costs, deviations), the precedence rows of the paper, the stages of the paper and the (n, Gamma) settings of the paper;
the reference values of n = 5 are re-computed by enumeration for one instance."""
import csv
import itertools
import math
import re
import unittest

from files import COLLECTIONS, ROOT, Mps, Par, read_aux

NAME = "scheduling_Rodriguez_Ballesteros_et_al_2026"
COLLECTION = COLLECTIONS / NAME
SOURCE = ROOT / "robust" / "generate" / NAME / "src"

# n -> (continuous budgets, discrete budgets): Gamma = ceil(u n) for the uncertainty levels of the paper
BUDGETS = {
    5: ([], [1, 2]), 10: ([], [2, 3]), 15: ([5, 8, 11], [3, 5]), 20: ([6, 10, 14], []),
    25: ([3, 5, 8, 13], []), 30: ([3, 6, 9], []), 35: ([4, 7], []), 40: ([4, 8], []),
}


def read_source(name):
    numbers = lambda s: [int(x) for x in re.findall(r"\d+", s)]
    n, durations, matrices, current = None, None, {}, None
    for line in (SOURCE / f"{name}.txt").read_text().splitlines():
        if line.startswith("Jobs"):
            n = numbers(line.split("=")[1])[0]
        elif line.startswith("Durations"):
            durations = numbers(line.split("=")[1])
        elif line.startswith("Nominal cost"):
            current = matrices.setdefault("cost", [])
        elif line.startswith("Max. deviation cost"):
            current = matrices.setdefault("deviation", [])
        elif current is not None and numbers(line):
            current.append(numbers(line))
    return n, durations, matrices["cost"], matrices["deviation"]


def robust_value(durations, cost, deviation, gamma):
    """min over orders, max over the scenarios of U_D(gamma), min over the schedules of the order."""
    n, T, best = len(durations), len(cost[0]), math.inf

    def schedules(order, k=0, earliest=0, acc=()):
        if k == len(order):
            yield acc
            return
        for s in range(earliest, T):
            yield from schedules(order, k + 1, s + durations[order[k]], acc + ((order[k], s),))

    for order in itertools.permutations(range(n)):
        cells_of = [set(s) for s in schedules(order)]
        base = [sum(cost[j][t] for j, t in s) for s in cells_of]
        worst = min(base)
        for support in itertools.combinations(sorted(set().union(*cells_of)), gamma):
            worst = max(worst, min(b + sum(deviation[j][t] for j, t in support if (j, t) in s)
                                   for b, s in zip(base, cells_of)))
        best = min(best, worst)
    return best


class Scheduling(unittest.TestCase):

    def test_instances_and_sets(self):
        instances = sorted(p.name for p in COLLECTION.iterdir() if p.is_dir())
        self.assertEqual(len(instances), 160)
        for instance in instances:
            n = int(re.match(r"Problem_n(\d+)_", instance).group(1))
            continuous, discrete = BUDGETS[n]
            expected = {f"continuous_budgeted-{g}.mps" for g in continuous} | {f"discrete_budgeted-{g}.mps" for g in discrete}
            with self.subTest(instance=instance):
                self.assertEqual({p.name for p in (COLLECTION / instance / "uncertainty_sets").iterdir()}, expected)

    def test_models(self):
        for instance in ["Problem_n5_g4_c1.2_run0", "Problem_n5_g4_c1.2_run7", "Problem_n10_g4_c1.2_run3"]:
            n, d, cost, deviation = read_source(instance)
            T = len(cost[0])
            self.assertEqual(T, math.floor(1.2 * sum(d) + 1e-9))
            for model in ["time_indexed", "start_time_big_m"]:
                with self.subTest(instance=instance, model=model):
                    folder = COLLECTION / instance / "models" / model
                    mps, par = Mps(folder / "model.mps"), Par(folder / "uncertainty.par")
                    second_vars, second_ctrs = read_aux(folder / "stages.aux")
                    y = {f"y_{i}_{j}" for i in range(n) for j in range(n) if i != j}
                    x = {f"x_{j}_{t}" for j in range(n) for t in range(T)}
                    # data: nominal costs in the objective, deviations as uncertain objective coefficients
                    for j, t in itertools.product(range(n), range(T)):
                        self.assertEqual(mps.obj[f"x_{j}_{t}"], cost[j][t])
                        self.assertEqual(par.obj[f"x_{j}_{t}"], {f"u_{j}_{t}": deviation[j][t]})
                    self.assertTrue({v for v, c in mps.obj.items() if c != 0} <= x)
                    self.assertEqual(set(par.obj), x)
                    # stages: the order is the only first-stage decision
                    self.assertEqual(set(mps.lb) - second_vars, y)
                    self.assertTrue(y <= mps.integer)
                    self.assertEqual(x & mps.integer, x if model == "start_time_big_m" else set())
                    first_ctrs = set(mps.rows) - second_ctrs
                    self.assertEqual(len(first_ctrs), n * (n - 1) // 2 + n * (n - 1) * (n - 2))
                    for j in range(n):
                        self.assertEqual(mps.coef[f"start_{j}"], {f"x_{j}_{t}": 1. for t in range(T)})
                        self.assertEqual((mps.rows[f"start_{j}"], mps.rhs[f"start_{j}"]), ("E", 1.))
                    for i, j in itertools.permutations(range(n), 2):
                        if model == "time_indexed":
                            for t in range(T):
                                row = f"prec_{i}_{j}_{t}"
                                expected = {f"y_{i}_{j}": 1., f"X_{j}_{min(t + d[i] - 1, T - 1)}": 1.}
                                if t > 0:
                                    expected[f"X_{i}_{t - 1}"] = -1.
                                self.assertEqual(mps.coef[row], expected)
                                self.assertEqual((mps.rows[row], mps.rhs[row]), ("L", 1.))
                        else:
                            row, M = f"prec_{i}_{j}", T - 1 + d[i]
                            self.assertEqual(mps.coef[row], {f"S_{j}": 1., f"S_{i}": -1., f"y_{i}_{j}": -M})
                            self.assertEqual((mps.rows[row], mps.rhs[row]), ("G", d[i] - M))

    def test_reference_values(self):
        with (ROOT / "robust" / "results" / "best_known.csv").open(newline="") as f:
            rows = [r for r in csv.DictReader(f) if r["collection"] == NAME]
        self.assertEqual(len(rows), 80)
        instance = "Problem_n5_g4_c1.2_run3"
        n, d, cost, deviation = read_source(instance)
        for gamma in [1, 2]:
            value = robust_value(d, cost, deviation, gamma)
            for model in ["time_indexed", "start_time_big_m"]:
                row = next(r for r in rows if (r["instance"], r["model"], r["uncertainty_set"]) == (instance, model, f"discrete_budgeted-{gamma}"))
                self.assertEqual(float(row["objective"]), value)
                self.assertEqual(row["status"], "optimal")


if __name__ == "__main__":
    unittest.main()
