"""Unit tests: exact GX palette, original VDP name-table addressing and flips."""
import unittest
from rage_vdp_planes import gx_rgb565_palette,planes

class PlaneTests(unittest.TestCase):
    def fixture(self, tile_descriptor=1):
        v=bytearray(65536);c=bytearray(128);reg=bytearray(32)
        reg[2]=0x30;reg[4]=7;reg[16]=0;reg[13]=0
        v[0xC000:0xC002]=tile_descriptor.to_bytes(2,'big')
        v[32]=0x10
        c[2:4]=(0x0eee).to_bytes(2,'big')
        return bytes(v),bytes(c),bytes(reg)
    def test_gx_rgb565_is_not_naive_8bit_scaling(self):
        _,c,_=self.fixture()
        self.assertEqual(gx_rgb565_palette(c)[1],(238,238,238,255))
        self.assertEqual(gx_rgb565_palette(c)[0],(0,0,0,255))
    def test_one_nontransparent_pattern_pixel_from_vram(self):
        v,c,r=self.fixture()
        a=planes(v,c,r,width=8,height=8)['A'][0]
        self.assertEqual(a.getpixel((0,0)),(238,238,238,255))
        self.assertEqual(a.getpixel((1,0)),(0,0,0,0))
        self.assertEqual(a.getpixel((0,1)),(0,0,0,0))
    def test_horizontal_flip_uses_hardware_pattern_attribute(self):
        v,c,r=self.fixture(tile_descriptor=0x0801)
        a=planes(v,c,r,width=8,height=8)['A'][0]
        self.assertEqual(a.getpixel((0,0)),(0,0,0,0))
        self.assertEqual(a.getpixel((7,0)),(238,238,238,255))
    def test_vertical_flip_uses_hardware_pattern_attribute(self):
        v,c,r=self.fixture(tile_descriptor=0x1001)
        a=planes(v,c,r,width=8,height=8)['A'][0]
        self.assertEqual(a.getpixel((0,7)),(238,238,238,255))
if __name__=='__main__':unittest.main()
