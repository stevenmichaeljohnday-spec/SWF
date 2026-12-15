import unittest
from gx_memory_convert import convert
from rage_vdp_capture import decode_palette

class TestGXConversion(unittest.TestCase):
    def test_native_packed_colours(self):
        b=bytearray(128)
        b[2:4]=(7).to_bytes(2,"little")
        b[4:6]=(7<<3).to_bytes(2,"little")
        b[6:8]=(7<<6).to_bytes(2,"little")
        _,cram=convert(bytes(65536),b)
        p=decode_palette(cram)
        self.assertEqual(p[1],(255,0,0,255))
        self.assertEqual(p[2],(0,255,0,255))
        self.assertEqual(p[3],(0,0,255,255))
    def test_swap_vram_words(self):
        v,c=convert(bytes([0x34,0x12,0xcd,0xab])+bytes(65532),bytes(128))
        self.assertEqual(v[:4],bytes([0x12,0x34,0xab,0xcd]))
    def test_input_lengths_are_strict(self):
        with self.assertRaises(ValueError):convert(bytes(12),bytes(128))
if __name__=="__main__":unittest.main()
