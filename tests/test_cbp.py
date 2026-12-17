"""Regression tests for cbp_Hanasusanto_et_al_2015 (capital budgeting, Hanasusanto et al. 2015, Section 4.3) and
cbpl_Subramanyam_et_al_2020 (with loans, Subramanyam et al. 2020, Section 4.3), which share their instances.

Until May 2026, the generator used the nominal profits r0 = c0 / 5 in the budget constraint and the nominal costs c0
in the objective, so that the budget B = e^T c0 / 2 never bound. These tests check, on every instance, that
  - the budget constraint has the nominal costs c0_i and right-hand side B = e^T c0 / 2,
  - the objective has the nominal profits r0_i = c0_i / 5 (and kappa r0_i for y), negated (maximization),
  - the uncertain deviations are c0_i Phi_i^T u / 2 and r0_i Psi_i^T u / 2 with Phi_i, Psi_i on the unit simplex,
  - y (and y0) are the second-stage variables.
"""
import math
import unittest

from files import COLLECTIONS, Mps, Par, read_aux

COLLECTION = {"uncertain_obj_and_matrix": COLLECTIONS / "cbp_Hanasusanto_et_al_2015",
              "uncertain_obj_and_matrix_loans": COLLECTIONS / "cbpl_Subramanyam_et_al_2020"}
KAPPA, LAMBDA, MU = 0.8, 0.12, 1.2


def close(a: float, b: float) -> bool:
    return math.isclose(a, b, rel_tol=1e-9, abs_tol=1e-12)


class CapitalBudgeting(unittest.TestCase):

    def test_costs_and_profits(self):
        for model_name, collection in COLLECTION.items():
            instances = sorted(p for p in collection.iterdir() if p.is_dir())
            self.assertEqual(len(instances), 120)
            for instance in instances:
                n = int(instance.name.split("_")[1][1:])
                with self.subTest(instance=instance.name, model=model_name):
                    folder = instance / "models" / model_name
                    mps, par = Mps(folder / "model.mps"), Par(folder / "uncertainty.par")
                    loans = model_name.endswith("loans")
                    c0 = [mps.coef["budget"][f"x_{i}"] for i in range(n)]
                    r0 = [-mps.obj[f"x_{i}"] for i in range(n)]
                    self.assertTrue(close(mps.rhs["budget"], sum(c0) / 2), "B = e^T c0 / 2")
                    for i in range(n):
                        self.assertTrue(close(r0[i], c0[i] / 5), "r0 = c0 / 5 (costs and profits swapped?)")
                        self.assertTrue(close(mps.coef["budget"][f"y_{i}"], c0[i]))
                        self.assertTrue(close(-mps.obj[f"y_{i}"], KAPPA * r0[i]))
                        phi = par.mat[("budget", f"x_{i}")]
                        psi = par.obj[f"x_{i}"]
                        self.assertTrue(all(v >= 0 for v in phi.values()))
                        self.assertTrue(close(sum(phi.values()), c0[i] / 2), "c_i(u) = (1 + Phi_i^T u / 2) c0_i")
                        self.assertTrue(close(sum(psi.values()), -r0[i] / 2), "r_i(u) = (1 + Psi_i^T u / 2) r0_i")
                        self.assertEqual(par.mat[("budget", f"y_{i}")], phi)
                        for u, v in par.obj[f"y_{i}"].items():
                            self.assertTrue(close(v, KAPPA * psi[u]))
                    second_vars, second_ctrs = read_aux(folder / "stages.aux")
                    self.assertEqual({v for v in second_vars if not v.startswith("y")}, set())
                    self.assertEqual(second_ctrs, set(mps.rows))
                    if loans:
                        self.assertTrue(close(mps.obj["x0"], LAMBDA) and close(mps.obj["y0"], LAMBDA * MU))
                        self.assertTrue(close(mps.coef["budget"]["x0"], -1) and close(mps.coef["budget"]["y0"], -1))
                        self.assertTrue(close(mps.rhs["first_stage_budget"], sum(c0) / 2))
                        for i in range(n):
                            self.assertTrue(close(mps.coef["first_stage_budget"][f"x_{i}"], c0[i]))
                            self.assertEqual(par.mat[("first_stage_budget", f"x_{i}")], par.mat[("budget", f"x_{i}")])
                        self.assertIn("y0", second_vars)
                        self.assertNotIn("x0", second_vars)

    def test_budget_binds(self):
        """With the correct data, the nominal budget cannot fund all projects (it is e^T c0 / 2)."""
        for instance in sorted(p for p in COLLECTION["uncertain_obj_and_matrix"].iterdir() if p.is_dir()):
            mps = Mps(instance / "models" / "uncertain_obj_and_matrix" / "model.mps")
            total = sum(v for k, v in mps.coef["budget"].items() if k.startswith("x_"))
            self.assertLess(mps.rhs["budget"], total)

    def test_same_instances(self):
        """Both collections are built from the same random instances (same nominal costs)."""
        for instance in sorted(p for p in COLLECTION["uncertain_obj_and_matrix"].iterdir() if p.is_dir()):
            a = Mps(instance / "models" / "uncertain_obj_and_matrix" / "model.mps")
            b = Mps(COLLECTION["uncertain_obj_and_matrix_loans"] / instance.name / "models" / "uncertain_obj_and_matrix_loans" / "model.mps")
            self.assertEqual({k: v for k, v in a.coef["budget"].items() if k.startswith("x_")},
                             {k: v for k, v in b.coef["budget"].items() if k.startswith("x_")})


if __name__ == "__main__":
    unittest.main()
