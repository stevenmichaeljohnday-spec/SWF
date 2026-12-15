"""Hardware-behaviour tests only; fixtures are artificial graphics, NOT wrestlers."""
import unittest
from rage_vdp_capture import decode_palette,parse_sat,compose

class TestHardwareSpriteCapture(unittest.TestCase):
    def setUp(self):
        self.vram=bytearray(65536);self.cram=bytearray(128);self.sat=0xF800
        self.cram[2:4]=bytes((0,14))
        self.cram[4:6]=bytes((0,224))
    def entry(self,i,x,y,w,h,tile,link=0,hflip=False):
        pos=self.sat+i*8
        self.vram[pos:pos+2]=(y+128).to_bytes(2,"big")
        self.vram[pos+2]=((w-1)<<2)|(h-1)
        self.vram[pos+3]=link
        self.vram[pos+4:pos+6]=(tile | (0x800 if hflip else 0)).to_bytes(2,"big")
        self.vram[pos+6:pos+8]=(x+128).to_bytes(2,"big")
    def tile(self,i,n):
        self.vram[i*32:i*32+32]=bytes([(n<<4)|n])*32
    def test_cram_rgb(self):
        pal=decode_palette(self.cram)
        self.assertEqual(pal[1],(255,0,0,255))
        self.assertEqual(pal[2],(0,255,0,255))
    def test_linked_priority_and_transparency(self):
        self.tile(0,1);self.tile(1,2)
        self.entry(0,0,0,1,1,0,link=1)
        self.entry(1,0,0,1,1,1)
        sprites=parse_sat(self.vram,self.sat)
        self.assertEqual([x["index"] for x in sprites],[0,1])
        img=compose(self.vram,self.cram,sprites,16,16)
        self.assertEqual(img.getpixel((0,0)),(255,0,0,255))
        self.assertEqual(img.getpixel((12,12)),(0,0,0,0))
    def test_column_major(self):
        for i in range(4):self.tile(i,1 if i%2==0 else 2)
        self.entry(0,0,0,2,2,0)
        img=compose(self.vram,self.cram,parse_sat(self.vram,self.sat),16,16)
        self.assertEqual(img.getpixel((1,1)),(255,0,0,255))
        self.assertEqual(img.getpixel((1,9)),(0,255,0,255))
        self.assertEqual(img.getpixel((9,1)),(255,0,0,255))
        self.assertEqual(img.getpixel((9,9)),(0,255,0,255))
    def test_flip_within_tile(self):
        self.vram[0]=0x12
        self.entry(0,0,0,1,1,0,hflip=True)
        img=compose(self.vram,self.cram,parse_sat(self.vram,self.sat),8,8)
        self.assertEqual(img.getpixel((6,0)),(0,255,0,255))
        self.assertEqual(img.getpixel((7,0)),(255,0,0,255))
if __name__=="__main__":unittest.main()
