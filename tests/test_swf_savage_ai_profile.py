"""CP353: independently materialized Savage AI roll odds, not ROM fallback."""
import pathlib
import unittest

FILE = pathlib.Path(__file__).resolve().parents[1] / "data/native_profiles/12.txt"
EXPECTED = {
    "ws_run_in_roll": [12, 88],
    "ws_run_away_roll": [25, 75],
    "ws_toprope_roll": [10, 90, 25, 75],
}

class SavageAIProfile(unittest.TestCase):
    def test_original_compatible_odds_materialized(self):
        rows = {}
        for line in FILE.read_text().splitlines():
            tokens = line.split()
            assert len(tokens) >= 4
            name, count, width = tokens[:3]
            values = [int(x) for x in tokens[3:]]
            self.assertEqual(len(values), int(count))
            self.assertIn(int(width), (1, 2))
            rows[name] = values
        for key, want in EXPECTED.items():
            self.assertEqual(rows[key], want)
            for i in range(0, len(want), 2):
                self.assertEqual(sum(want[i:i+2]), 100)

if __name__ == "__main__":
    unittest.main()
