import unittest
from tools.swf_rr_organic_audit import audit

class NativeRumbleAuditTests(unittest.TestCase):
    def test_organic_is_progress_not_winner(self):
        r = audit("swf-rr: frame=0 2 starter event, 2 queued, 4 total distinct\n"
                  "swf-rr: frame=100 entrant 3/4 wrestler=9, arena=3\n"
                  "swf-rr: frame=200 organic outside landing -> elimination w9\n")
        self.assertEqual(r["organic_eliminations"], 1)
        self.assertFalse(r["complete_finite_match_verified"])

    def test_restart_is_not_continuous_game(self):
        r = audit("swf-rr: 2 starter event, 2 queued, 4 total distinct\n"
                  "swf-rr: 2 starter event, 2 queued, 4 total distinct\n"
                  "rumble: w0 wins -> ceremony (0x20254)\n")
        self.assertTrue(r["restarted_or_multiple_games"])
        self.assertFalse(r["complete_finite_match_verified"])

    def test_probe_is_not_organic(self):
        r = audit("swf-rr: 2 starter event, 0 queued, 2 total distinct\n"
                  "swf-rr: CP345 controlled backdrop START (not elimination injection)\n"
                  "swf-rr: organic outside landing -> elimination w1\n")
        self.assertEqual(r["organic_eliminations"], 0)

    def test_complete_requires_all_entrants(self):
        r = audit("swf-rr: 2 starter event, 2 queued, 4 total distinct\n"
                  "swf-rr: entrant 3/4 wrestler=9, arena=3\n"
                  "swf-rr: entrant 4/4 wrestler=10, arena=3\n"
                  "rumble: w10 wins -> ceremony (0x20254)\n")
        self.assertTrue(r["complete_finite_match_verified"])

if __name__ == "__main__":
    unittest.main()
