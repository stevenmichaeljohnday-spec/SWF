"""Clang-compiled opt-in VDP dumper -> native GX format -> canonical VRAM -> PNG.
Uses synthetic pixels; does NOT assert that a WWF wrestler has been captured.
"""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest
from patch_gx_capture import HELPER
from gx_memory_convert import convert
from rage_vdp_capture import parse_sat,compose

class TestCaptureThroughNativeC(unittest.TestCase):
    def test_clang_emulator_dump_conversion_and_png(self):
        prefix='''#include <stdio.h>\n#include <stdlib.h>\n#include <stdint.h>\n'''
        prefix+='''unsigned char vram[65536],cram[128],sat[1024],reg[32];\n'''
        prefix+='''unsigned short satb=0xF800;int vwidth=320,vheight=224;\n'''
        suffix='''\nint main(void) {\n'''
        suffix+=''' for(int i=0;i<32;i++)vram[i]=0x11;\n'''
        suffix+=''' cram[2]=7;vram[0xf800]=0x80;vram[0xf806]=0x80;\n'''
        suffix+=''' reg[5]=0x7c;swf_vdp_dump_if_requested();return 0;\n}\n'''
        with tempfile.TemporaryDirectory() as dirname:
            root=Path(dirname)
            input_file=root/"test.c"
            input_file.write_text(prefix+HELPER+suffix)
            subprocess.run(["clang","-std=c11","-O1","-Wall","-Wextra","-Werror",
                            "-o",str(root/"test"),str(input_file)],
                           check=True,capture_output=True,text=True)
            env=os.environ.copy()
            env.update({"RAGE_VDP_CAPTURE_DIR":str(root),"RAGE_VDP_INTERVAL":"1",
                        "RAGE_VDP_FIRST_FRAME":"1"})
            subprocess.run([str(root/"test")],env=env,check=True,
                           capture_output=True,text=True)
            basename=root/"frame_00000001"
            raw_v=(root/"frame_00000001.vram-native").read_bytes()
            raw_c=(root/"frame_00000001.cram-native").read_bytes()
            import json
            meta=json.loads((root/"frame_00000001.meta.json").read_text())
            self.assertEqual(meta["satb"],0xf800)
            v,c=convert(raw_v,raw_c)
            image=compose(v,c,parse_sat(v,meta["satb"]),320,224)
            self.assertEqual(image.getpixel((0,0)),(255,0,0,255))
            self.assertEqual(image.getpixel((9,9)),(0,0,0,0))
            image.save(root/"synthetic.png")
            self.assertTrue((root/"synthetic.png").is_file())
if __name__=="__main__":unittest.main()
