from __future__ import annotations
import tempfile
import unittest
from pathlib import Path
from PIL import Image
from cp434_stage_andre import stage, original_xbgr444, native_direct_tiles, restore_direct_tiles, CANVAS, source_select_avatar

class AndreSourceTests(unittest.TestCase):
    def test_original_1989_xbgr444(self):
        self.assertEqual(original_xbgr444(255,51,170),0xA3F)
        self.assertEqual(original_xbgr444(0,0,0),0)
        self.assertEqual(original_xbgr444(255,238,153),0x9EF)
    def test_reject_non_source_colour(self):
        for rgb in ((32,0,0),(-17,0,0),(256,0,0),(True,0,0)):
            with self.assertRaises(ValueError):original_xbgr444(*rgb)
    def test_never_substitute_forged_source(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d);fake=p/'fake.png';out=p/'out'
            Image.new('RGBA',(49,102),(255,0,0,255)).save(fake)
            with self.assertRaisesRegex(ValueError,'original source RGBA changed'):
                stage(fake,out)
            self.assertFalse(out.exists())
    def test_source_unchanged_native_selection_portrait(self):
        src=Image.new('RGBA',(49,102),(0,0,0,0))
        src.putpixel((18,14),(255,238,153,255))
        av=source_select_avatar(src)
        self.assertEqual(av.size,(80,80))
        self.assertEqual(av.getpixel((33,8)),src.getpixel((18,14)))
        self.assertEqual(av.crop((15,0,64,80)).tobytes(),
                         src.crop((0,6,49,86)).tobytes())
    def test_refuse_overwrite(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d);(p/'exists').mkdir()
            with self.assertRaisesRegex(ValueError,'refusing existing'):
                stage(p/'missing.png',p/'exists')
    def test_direct_tile_roundtrip_full_opaque_colour_preservation(self):
        src=Image.new('RGBA',(49,102),(0,0,0,0))
        colours=[(0,0,0)]+[(i*17,0,0) for i in range(1,15)]
        for i,col in enumerate(colours):
            src.putpixel((i*3,i*7),(*col,255))
        sheet,pens,records,flipped,(x,y)=native_direct_tiles(src)
        expected=Image.new('RGBA',CANVAS,(0,0,0,0))
        expected.paste(src,(x,y))
        self.assertEqual(restore_direct_tiles(sheet,pens,records).tobytes(),expected.tobytes())
        self.assertEqual(len(records),len(flipped))
        self.assertTrue(all(a['tile']==b['tile'] for a,b in zip(records,flipped)))
if __name__=='__main__':unittest.main()
