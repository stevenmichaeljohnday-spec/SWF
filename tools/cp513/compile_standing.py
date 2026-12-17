#!/usr/bin/env python3
"""Compile approved RGBA standing PNGs to private native tile fixture; never edit inputs."""
import argparse
from collections import Counter
from pathlib import Path
from PIL import Image

def compile_image(path):
    im=Image.open(path).convert('RGBA'); w,h=im.size
    if not (1<=w<=128 and 1<=h<=160): raise ValueError('unsupported dimensions')
    pixels=list(im.getdata())
    if any(a not in (0,255) for r,g,b,a in pixels): raise ValueError('partial alpha')
    colors=[tuple((v+8)//17 for v in p[:3]) if p[3] else None for p in pixels]
    counts=Counter(c for c in colors if c is not None)
    if not counts: raise ValueError('empty sprite')
    palette=sorted(counts,key=lambda c:(-counts[c],c))[:15]
    mapping={c:min(range(len(palette)),key=lambda j:(sum((x-y)**2 for x,y in zip(c,palette[j])),j))+1 for c in counts}
    indices=[mapping.get(c,0) for c in colors]; tiles=[]; cells=[]
    for y in range(0,h,16):
        for x in range(0,w,16):
            tile=[indices[(y+dy)*w+x+dx] if y+dy<h and x+dx<w else 0 for dy in range(16) for dx in range(16)]
            if any(tile): cells.append((x-w//2,h-y)); tiles.extend(tile)
    pens=[0]+[r|(g<<4)|(b<<8) for r,g,b in palette]; pens += [0]*(16-len(pens))
    expected=[0 if not i else 0xff000000 | (palette[i-1][0]*17<<16) | (palette[i-1][1]*17<<8) | palette[i-1][2]*17 for i in indices]
    return w,h,pens,cells,tiles,expected,len(counts),sum(i!=0 for i in indices)

def main():
    p=argparse.ArgumentParser(); p.add_argument('input',type=Path); p.add_argument('output',type=Path); a=p.parse_args()
    files=sorted(a.input.glob('*.png'))
    if len(files)!=12: raise ValueError('expected 12 approved standing images')
    out=['/* Generated private fixture: do not commit. */','typedef struct { unsigned w,h,base,count; const uint16_t *pens; const swf_cell *cells; const uint8_t *tiles; const uint32_t *expected; } fixture;']; records=[]; base=0x10000
    for i,path in enumerate(files):
        w,h,pens,cells,tiles,expected,n,opaque=compile_image(path)
        def arr(typ,name,values): out.append(f'static const {typ} {name}{i}[]={{'+','.join(map(str,values))+'};')
        arr('uint16_t','p',pens); arr('uint8_t','t',tiles); arr('uint32_t','e',expected)
        out.append(f'static const swf_cell c{i}[]={{'+','.join('{%d,%d,%d}'%(x,y,base+j) for j,(x,y) in enumerate(cells))+'};')
        records.append(f'{{{w},{h},{base},{len(cells)},p{i},c{i},t{i},e{i}}}'); base+=len(cells)
        print(f'{path.name}: {w}x{h}, {n} RGB444 colours, {len(cells)} tiles, {opaque} opaque pixels')
    out.append('static const fixture fixtures[]={'+','.join(records)+'};'); a.output.write_text('\n'.join(out)+'\n')
if __name__=='__main__': main()
