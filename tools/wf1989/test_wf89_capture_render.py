"""Synthetic memory fixture. This is NOT an authentic game-frame capture."""
from pathlib import Path
import tempfile
import numpy as np
from PIL import Image
from wf89_capture_render import render

def go(lib:Path):
    with tempfile.TemporaryDirectory() as t:
        base=Path(t)
        tiles=np.zeros((16384,16,16),dtype=np.uint8)
        tiles[6,0,0]=1
        tiles[7,0,0]=2
        np.savez_compressed(base/'tiles.npz',tiles=tiles)
        ram=np.zeros(512,dtype=np.uint16)
        # position (40,65), sprite #6, bank3, chain2, enable1
        ram[:5]=[175,0x33,0,6,200]
        pal=np.zeros(384,dtype=np.uint16)
        pal[128+3*16+1]=0x000f
        pal[128+3*16+2]=0x00f0
        (base/'ram.bin').write_bytes(ram.astype('>u2').tobytes())
        (base/'palette.bin').write_bytes(pal.astype('>u2').tobytes())
        report=render(base/'tiles.npz',base/'ram.bin',base/'palette.bin',lib,base/'render')
        assert report['enabled_sprites']==1
        assert report['pixels_drawn']==2
        assert report['source_of_snapshot']=='user_provided_not_independently_authenticated'
        im=Image.open(base/'render'/'reconstructed_sprites_only.png')
        assert im.getpixel((40,49))==(255,0,0,255)
        assert im.getpixel((40,65))==(0,255,0,255)
        assert im.getpixel((40,50))==(0,0,0,0)
        (base/'ram.bin').write_bytes(b'bad')
        try:render(base/'tiles.npz',base/'ram.bin',base/'palette.bin',lib,base/'fail')
        except ValueError:pass
        else:raise AssertionError('invalid length accepted')
        assert not (base/'fail').exists()
        print('CP423_RAM_CAPTURE_PNG_AND_AUDIT_PASS')
if __name__=='__main__':
    import sys
    go(Path(sys.argv[1]))
