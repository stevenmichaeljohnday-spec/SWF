from __future__ import annotations
import unittest
from PIL import Image
from wf89_bulk_source_stage import tile_palette_plan, source_colors
from wf89_multibank_tiles import pose_tiles_multibank

class CP436PaletteTests(unittest.TestCase):
    @staticmethod
    def original_twenty_one_colour_fixture():
        im=Image.new('RGBA',(44,87),(0,0,0,0))
        # 11 unique original 4-bit colours in left tile, 10 in right tile:
        # two physical 16-pen banks required to preserve 21 distinct colours.
        colors=[(n*17,0,0) for n in range(11)]+[(0,n*17,17) for n in range(1,11)]
        for n,rgb in enumerate(colors):
            x=n%11; y=n//11
            if n<11:im.putpixel((x,y),(*rgb,255))
            else:im.putpixel((16+x,y),(*rgb,255))
        return im
    def test_two_palette_original_source_pixel_exact_roundtrip(self):
        im=self.original_twenty_one_colour_fixture()
        colors=source_colors(im)
        self.assertEqual(len(colors),21)
        plan=tile_palette_plan(im)
        self.assertEqual(plan['required_banks_by_greedy_plan'],2)
        sheet,palettes,records=pose_tiles_multibank(im,21,0,plan)
        self.assertEqual(len(palettes),2)
        self.assertEqual(len(records),2)
        self.assertEqual({r['pal']>>4 for r in records},{0,1})
        self.assertEqual(sheet.mode,'P')
    def test_unapproved_third_bank_fails_closed(self):
        im=self.original_twenty_one_colour_fixture()
        plan=tile_palette_plan(im)
        plan['required_banks_by_greedy_plan']=3
        with self.assertRaises(ValueError):
            pose_tiles_multibank(im,21,0,plan)
    def test_tile_needing_16_opaque_colours_rejected(self):
        im=Image.new('RGBA',(44,87),(0,0,0,0))
        for n in range(16):im.putpixel((n,0),(n*17,0,0,255))
        with self.assertRaisesRegex(ValueError,'source tile exceeds'):
            tile_palette_plan(im)
    def test_transparent_background_is_unchanged(self):
        im=self.original_twenty_one_colour_fixture()
        self.assertEqual(im.getpixel((43,86)),(0,0,0,0))
        plan=tile_palette_plan(im)
        sheet,palettes,records=pose_tiles_multibank(im,21,0,plan)
        self.assertTrue(all(len(p)==16 and p[0]==0 for p in palettes))
        self.assertEqual(len(records),2)
if __name__=='__main__':unittest.main()
