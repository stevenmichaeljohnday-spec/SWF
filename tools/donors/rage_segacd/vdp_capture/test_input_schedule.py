import json
import tempfile
import unittest
from pathlib import Path
from probe_libretro_headless import BUTTONS,read_input_schedule
class TestControllerSchedule(unittest.TestCase):
    def test_input_frames(self):
        with tempfile.TemporaryDirectory() as t:
            p=Path(t)/"inputs.json"
            p.write_text(json.dumps([
              {"start":15,"end":19,"buttons":["START","A"]},
              {"start":20,"end":25,"buttons":["RIGHT"]}]))
            x=read_input_schedule(p)
            self.assertEqual(x[0],(15,19,{BUTTONS["START"],BUTTONS["A"]}))
            self.assertEqual(x[1],(20,25,{BUTTONS["RIGHT"]}))
    def test_reject_unrecognized_buttons(self):
        with tempfile.TemporaryDirectory() as t:
            p=Path(t)/"inputs.json"
            p.write_text(json.dumps([{"start":1,"end":3,"buttons":["Q"]}]))
            with self.assertRaises(ValueError):read_input_schedule(p)
if __name__=="__main__":unittest.main()
