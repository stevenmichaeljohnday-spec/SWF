import unittest
from patch_gx_capture import instrument

class TestInjection(unittest.TestCase):
    def test_inject_and_reject_double_patch(self):
        src="#include <stdio.h>\nvoid retro_run(void)\n{\n   if (1)\n   {\n      system_frame_sms(do_skip);\n   }\n}\n"
        new=instrument(src)
        self.assertIn("swf_vdp_dump_if_requested();",new)
        self.assertIn('SWF_SAVE_BLOCK("vram-native"',new)
        self.assertIn('SWF_SAVE_BLOCK("cram-native"',new)
        self.assertIn('"%s.meta.json"',new)
        with self.assertRaises(ValueError):instrument(new)
    def test_fails_closed_when_anchor_missing(self):
        with self.assertRaises(ValueError):instrument("void retro_run(void) {}")
if __name__=="__main__":unittest.main()
