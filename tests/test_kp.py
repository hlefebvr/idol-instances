"""kp_Arslan_et_al_2021: every instance must be equation (43) of Arslan and Detienne for its raw data file, and its
uncertainty sets must include the paper's budget."""
import math
import unittest

from files import COLLECTIONS, ROOT, Mps, Par, read_aux

COLLECTION = COLLECTIONS / "kp_Arslan_et_al_2021"
RAW = ROOT / "robust" / "generate" / "kp_Arslan_et_al_2021" / "src"


def fmt(x: float) -> str:
    return str(int(x)) if float(x).is_integer() else repr(float(x))


class KnapsackWithRepair(unittest.TestCase):

    def test_equation_43(self):
        raw_files = sorted(p for p in RAW.iterdir() if p.name.startswith("RKP_"))
        self.assertEqual(len(raw_files), 504)
        for raw in raw_files:
            with self.subTest(instance=raw.name):
                numbers = raw.read_text().split()
                n, capacity, gamma = int(numbers[0]), float(numbers[1]), float(numbers[2])
                items = [tuple(map(float, numbers[3 + 5 * i: 8 + 5 * i])) for i in range(n)]  # p_bar p_hat t c f
                folder = COLLECTION / raw.name / "models" / "uncertain_obj"
                mps, par = Mps(folder / "model.mps"), Par(folder / "uncertainty.par")
                self.assertEqual(mps.rhs["capacity"], capacity)
                for i, (p_bar, p_hat, t, c, f) in enumerate(items):
                    self.assertTrue(math.isclose(mps.obj.get(f"x_{i}", 0.), f - p_bar))
                    self.assertTrue(math.isclose(mps.obj.get(f"y_{i}", 0.), -f))
                    self.assertEqual(mps.obj.get(f"r_{i}", 0.), 0.)
                    self.assertEqual(par.obj[f"y_{i}"], {f"u_{i}": p_hat})
                    self.assertEqual(par.obj[f"r_{i}"], {f"u_{i}": -p_hat})
                    self.assertEqual(mps.coef["capacity"].get(f"y_{i}"), c)
                    self.assertEqual(mps.coef["capacity"].get(f"r_{i}"), t)
                    self.assertEqual(mps.coef[f"wo_repair_{i}"], {f"y_{i}": 1., f"x_{i}": -1.})
                    self.assertEqual(mps.coef[f"w_repair_{i}"], {f"r_{i}": 1., f"y_{i}": -1.})
                second_vars, second_ctrs = read_aux(folder / "stages.aux")
                self.assertEqual(second_vars, {f"{v}_{i}" for v in "yr" for i in range(n)})
                self.assertEqual(second_ctrs, set(mps.rows))
                sets = {p.stem for p in (COLLECTION / raw.name / "uncertainty_sets").iterdir()}
                self.assertIn(f"budgeted-{fmt(gamma)}", sets)


if __name__ == "__main__":
    unittest.main()
