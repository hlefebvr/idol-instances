"""ruc_Bertsimas_et_al_2013 and ruc_cp_Bertsimas_et_al_2013: nodal loads and deviations from the PGLib-UC demand and
the RTS-GMLC bus shares, the first stage made of the commitment variables only, the PGLib-UC costs, and the
per-period budgets k sqrt(N_d)."""
import csv
import json
import math
import unittest

from files import COLLECTIONS, ROOT, Mps, Par, read_aux

RAW = ROOT / "robust" / "generate" / "ruc_Bertsimas_et_al_2013" / "src" / "raw"
DAY = "2020-07-06"


class RobustUnitCommitment(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = json.loads((RAW / "pglib-uc" / f"{DAY}.json").read_text())
        buses = list(csv.DictReader((RAW / "rts-gmlc" / "bus.csv").open()))
        total = sum(float(b["MW Load"]) for b in buses)
        cls.share = {b["Bus ID"]: float(b["MW Load"]) / total for b in buses}

    def check_common(self, folder):
        mps, par = Mps(folder / "model.mps"), Par(folder / "uncertainty.par")
        second_vars, _ = read_aux(folder / "stages.aux")
        first = set(mps.lb) - second_vars
        self.assertTrue(first and all(v.split("_")[0] in ("u", "v", "w", "delta") for v in first))
        self.assertTrue(first <= mps.integer)
        T = self.data["time_periods"]
        for name, g in self.data["thermal_generators"].items():
            for t in range(1, T + 1):
                self.assertEqual(mps.obj[f"u_{name}_{t}"], g["piecewise_production"][0]["cost"])
                for s, startup in enumerate(g["startup"]):
                    self.assertEqual(mps.obj.get(f"delta_{name}_{s}_{t}", 0.), startup["cost"])
        for t in range(1, T + 1):
            self.assertTrue(math.isclose(mps.rhs[f"reserves_{t}"], self.data["reserves"][t - 1], rel_tol=1e-9))
        return mps, par

    def test_network(self):
        mps, par = self.check_common(COLLECTIONS / "ruc_Bertsimas_et_al_2013" / f"rts_gmlc_{DAY}" / "models" / "dc_network")
        for t in range(1, self.data["time_periods"] + 1):
            D = self.data["demand"][t - 1]
            self.assertTrue(math.isclose(sum(mps.rhs.get(f"balance_{b}_{t}", 0.) for b in self.share), D, rel_tol=1e-9))
            for b, s in self.share.items():
                self.assertTrue(math.isclose(mps.rhs.get(f"balance_{b}_{t}", 0.), D * s, rel_tol=1e-9, abs_tol=1e-9))
                expected = {} if s == 0 else {f"up_{b}_{t}": .1 * D * s, f"um_{b}_{t}": -.1 * D * s}
                self.assertEqual(set(par.rhs.get(f"balance_{b}_{t}", {})), set(expected))
                for p, value in expected.items():
                    self.assertTrue(math.isclose(par.rhs[f"balance_{b}_{t}"][p], value, rel_tol=1e-9))

    def test_copper_plate(self):
        mps, par = self.check_common(COLLECTIONS / "ruc_cp_Bertsimas_et_al_2013" / f"rts_gmlc_{DAY}" / "models" / "copper_plate")
        for t in range(1, self.data["time_periods"] + 1):
            D = self.data["demand"][t - 1]
            self.assertEqual(mps.rhs[f"balance_{t}"], D)
            deviation = par.rhs[f"balance_{t}"]
            self.assertEqual(len(deviation), 2 * sum(s > 0 for s in self.share.values()))
            self.assertTrue(math.isclose(sum(v for p, v in deviation.items() if p.startswith("up_")), .1 * D, rel_tol=1e-9))

    def test_budgets(self):
        n_loads = sum(s > 0 for s in self.share.values())
        for collection in ["ruc_Bertsimas_et_al_2013", "ruc_cp_Bertsimas_et_al_2013"]:
            folder = COLLECTIONS / collection / f"rts_gmlc_{DAY}" / "uncertainty_sets"
            budgets = sorted(float(p.stem.split("-")[1]) for p in folder.iterdir())
            self.assertEqual(budgets, [round(k * math.sqrt(n_loads), 4) for k in (.5, 1, 1.5, 2, 2.5, 3)])
            mps = Mps(folder / f"nodal_budgeted-{budgets[0]:g}.mps")
            self.assertEqual(len(mps.coef["budget_1"]), 2 * n_loads)
            self.assertEqual(mps.rhs["budget_1"], budgets[0])


if __name__ == "__main__":
    unittest.main()
