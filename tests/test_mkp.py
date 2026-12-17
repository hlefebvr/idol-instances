"""mkp_Lefebvre_et_al_2024: in the capacity constraints, y has the nominal weight w and z the increase wbar - w, so
that a deviated item weighs wbar (the worst-case weight of the raw files)."""
import unittest

from files import COLLECTIONS, ROOT, Mps

COLLECTION = COLLECTIONS / "mkp_Lefebvre_et_al_2024"
RAW = ROOT / "robust" / "generate" / "mkp_Lefebvre_et_al_2024" / "src"


def read_raw(path):
    tokens = path.read_text().split()
    n, K = int(tokens[0]), int(tokens[1])
    pos = 3
    capacities = [float(t) for t in tokens[pos:pos + K]]; pos += K
    items = []
    for _ in range(n):
        items.append(tuple(float(t) for t in tokens[pos:pos + 3])); pos += 3  # profit, w, wbar
    return n, K, capacities, items


class MultipleKnapsack(unittest.TestCase):

    def test_weights(self):
        raws = sorted(RAW.glob("*.txt"))
        self.assertEqual(len(raws), 210)
        for raw in raws:
            n, K, capacities, items = read_raw(raw)
            folder = COLLECTION / raw.stem / "models"
            mps = Mps(folder / "uncertain_rhs" / "model.mps")
            for k in range(K):
                row = f"capacity_{k}"
                for j, (p, w, wbar) in enumerate(items):
                    with self.subTest(instance=raw.stem, j=j, k=k):
                        self.assertEqual(mps.coef[row].get(f"y_{j}_{k}", 0.), w)
                        self.assertEqual(mps.coef[row].get(f"z_{j}_{k}", 0.), wbar - w)
                        self.assertGreaterEqual(wbar, w)
                        self.assertEqual(mps.obj.get(f"y_{j}_{k}", 0.), -p)
            self.assertEqual(sorted(p.name for p in folder.iterdir()), ["uncertain_rhs"])


if __name__ == "__main__":
    unittest.main()
