#!/usr/bin/env python3
"""Exact bitplane extraction for WWF Superstars 1989 sprites per MAME Technos driver.
Produces raw 16x16, 4bpp tile *library*. Colour-bank RAM, sprite composition,
character ownership and animation timing require original RAM frame snapshots.
Public source deliberately excludes ROM pixels/bytes.
"""
import argparse,hashlib,json,zipfile
from pathlib import Path
import numpy as np
from PIL import Image
ROM_FILES=[('c951.114',0x80000),('24j4-0.115',0x40000),('24j5-0.116',0x40000),('c950.117',0x80000),('24j2-0.118',0x40000),('24j3-0.119',0x40000)]
XOFF=[3,2,1,0,131,130,129,128,259,258,257,256,387,386,385,384]
YOFF=[i*8 for i in range(16)]
def load_region(rom):
    chunks=[]
    with zipfile.ZipFile(rom) as z:
        for name,size in ROM_FILES:
            b=z.read(name)
            if len(b)!=size:raise ValueError(f'{name} size mismatch')
            chunks.append(b)
    buf=b''.join(chunks)
    if len(buf)!=0x200000:raise ValueError('sprite region width incorrect')
    return np.frombuffer(buf,dtype=np.uint8)
def decode(region):
    # gfx_layout: 4 planes at halves+0, halves+4, 0, +4;
    # x,y bit offsets and 64-byte tile stride per half.
    # CP426 corrected: MAME MSB-first address bit order, high-first pixel plane order.
    # CP422 LSB-first/low-first was materially wrong; real source pixels verified against MAME.
    if not isinstance(region,np.ndarray) or region.size!=0x200000 or region.dtype!=np.uint8:raise ValueError('sprite region must be 0x200000 bytes of uint8')
    n=0x100000//64
    tiles=np.zeros((n,16,16),dtype=np.uint8)
    for p,bitoff in enumerate((0x100000*8+0,0x100000*8+4,0,4)):
        for y,yoff in enumerate(YOFF):
            for x,xoff in enumerate(XOFF):
                index=np.arange(n,dtype=np.int32)*512+bitoff+yoff+xoff
                val=(region[index//8]>>(7-(index%8)))&1
                tiles[:,y,x] |= val.astype(np.uint8)<<(3-p)
    return tiles
def produce(rom,out):
    out.mkdir(parents=True,exist_ok=True)
    reg=load_region(rom);tiles=decode(reg)
    # Palette-independent diagnostic indexed tiles, not native game colours.
    palette=np.array([0,22,40,58,75,93,110,128,145,162,179,196,209,223,239,255],dtype=np.uint8)
    for block in range(4):
        a=tiles[block*4096:(block+1)*4096]
        atlas=a.reshape(64,64,16,16).transpose(0,2,1,3).reshape(1024,1024)
        Image.fromarray(palette[atlas],mode='L').save(out/f'sprites_index_{block:02}.png')
    np.savez_compressed(out/'raw_4bpp_tiles.npz',tiles=tiles)
    report={'rom_sha256':hashlib.sha256(rom.read_bytes()).hexdigest(),
       'sprite_region_sha256':hashlib.sha256(reg.tobytes()).hexdigest(),
       'sprite_region_bytes':len(reg),'tile_count':len(tiles),'tile_width':16,'tile_height':16,
       'pixels_per_tile':256,'pixel_index_range':[int(tiles.min()),int(tiles.max())],
       'nonblank_tiles':int(np.count_nonzero(np.any(tiles!=0,axis=(1,2)))),
       'layout':'MAME wwfsstar 16x16 MSB-first address bits, high-first plane weights (CP426 corrected)',
       'palette':'diagnostic indexed gray only; true RAM colour banks not inferred',
       'character_ownership':'unassigned','animation_and_sprite_composition':'not recovered',
       'native_wrestlers_integrated':0}
    (out/'superstars_tiles_report.json').write_text(json.dumps(report,indent=2)+'\n')
    return report
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--rom',type=Path,required=True);p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();print(json.dumps(produce(a.rom,a.out),indent=2))
