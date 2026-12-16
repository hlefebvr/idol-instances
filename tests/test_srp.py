"""srp_Subramanyam_2022: the demand deviations must be exactly 0.05 times the nominal demands, as in the authors'
code (they were rounded to integers until December 2026), and w must not be bounded above."""
import math
import unittest

from files import COLLECTIONS, Mps, Par

COLLECTION = COLLECTIONS / "srp_Subramanyam_2022"


class StaffRostering(unittest.TestCase):

    def test_demand_deviations(self):
        instances = sorted(p for p in COLLECTION.iterdir() if p.is_dir())
        self.assertEqual(len(instances), 20)
        fractional = 0
        for instance in instances:
            folder = instance / "models" / "uncertain_rhs"
            mps, par = Mps(folder / "model.mps"), Par(folder / "uncertainty.par")
            T = int(instance.name.split("_")[3][1:])
            for t in range(T):
                with self.subTest(instance=instance.name, t=t):
                    d0 = mps.rhs[f"demand_{t}"]
                    self.assertEqual(par.rhs[f"demand_{t}"], {f"u_{t}": par.rhs[f"demand_{t}"][f"u_{t}"]})
                    self.assertTrue(math.isclose(par.rhs[f"demand_{t}"][f"u_{t}"], 0.05 * d0, rel_tol=1e-12))
                    fractional += not float(par.rhs[f"demand_{t}"][f"u_{t}"]).is_integer()
                    self.assertEqual(mps.ub[f"w_{t}"], float("inf"))
        self.assertGreater(fractional, 0)


if __name__ == "__main__":
    unittest.main()
