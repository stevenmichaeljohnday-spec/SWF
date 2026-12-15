#!/usr/bin/env python3
"""Render Sega CD foreground/background planes directly from captured original VRAM.

Native VDP bus memory, no pixel generation. VSRAM is not included in the
original capture: optional vertical scroll defaults to 0 (diagnostic only).
"""
from pathlib import Path
import argparse
from PIL import Image
from rage_vdp_capture import decode_palette, u16

def gx_rgb565_palette(cram):
    """Exact Genesis Plus GX default RGB565 mapping (core/vdp_render.c MAKE_PIXEL)."""
    def red5(v):
        v=v*2
        return ((((v<<1)|(v>>3))&31)*255)//31
    def green6(v):
        v=v*2
        return ((((v<<2)|(v>>2))&63)*255)//63
    out=[]
    for i in range(64):
        c=u16(cram,i*2)
        r=(c>>1)&7;g=(c>>5)&7;b=(c>>9)&7
        out.append((red5(r),green6(g),red5(b),255))
    return out

def planes(vram,cram,regs,width=320,height=224,va=0,vb=0,palette_mode="gx"):
    if len(vram)!=65536 or len(cram)!=128 or len(regs)!=32:
        raise ValueError('Require complete VDP 64K VRAM, 128 CRAM and 32 registers')
    pal=gx_rgb565_palette(cram) if palette_mode=="gx" else decode_palette(cram)
    size_code=regs[16]
    sizes={0:32,1:64,3:128}
    cells_x=sizes.get(size_code&3);cells_y=sizes.get((size_code>>4)&3)
    if not cells_x or not cells_y:raise ValueError('Unsupported VDP plane size encoding')
    base_a=(regs[2]&0x38)<<10
    base_b=(regs[4]&0x07)<<13
    scroll=(regs[13]&0x3f)<<10
    mode=regs[11]&3
    def hscroll(y,plane_id):
        yy=0 if mode==0 else (y&~7 if mode==2 else y if mode==3 else 0)
        off=(scroll+yy*4+plane_id*2)&0xffff
        value=u16(vram,off)&0x3ff
        return value-1024 if value&0x200 else value
    out={}
    for label,base,pid,vscroll in [('A',base_a,0,va),('B',base_b,1,vb)]:
        im=Image.new('RGBA',(width,height))
        pixels=im.load()
        stats={'tile_ids':set(),'nonzero_pixels':0}
        for y in range(height):
            hs=hscroll(y,pid)
            sy=(y+vscroll)&(cells_y*8-1)
            ty=sy//8;dy=sy%8
            for x in range(width):
                sx=(x-hs)&(cells_x*8-1)
                tx=sx//8;dx=sx%8
                desc=u16(vram,(base+(ty*cells_x+tx)*2)&0xffff)
                tile=desc&0x7ff;palette=(desc>>13)&3
                py=7-dy if desc&0x1000 else dy
                px=7-dx if desc&0x0800 else dx
                p=vram[(tile*32+py*4+px//2)&0xffff]
                ci=(p>>4) if px%2==0 else p&15
                stats['tile_ids'].add(tile)
                if ci:
                    pixels[x,y]=pal[palette*16+ci]
                    stats['nonzero_pixels']+=1
        stats['tile_ids']=len(stats['tile_ids'])
        out[label]=(im,stats)
    return out

def main():
    p=argparse.ArgumentParser()
    p.add_argument('--vram',type=Path,required=True)
    p.add_argument('--cram',type=Path,required=True)
    p.add_argument('--reg',type=Path,required=True)
    p.add_argument('--out',type=Path,required=True)
    p.add_argument('--vscroll-a',type=int,default=0)
    p.add_argument('--vscroll-b',type=int,default=0)
    p.add_argument('--palette-mode',choices=('gx','linear'),default='gx')
    a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True)
    result=planes(a.vram.read_bytes(),a.cram.read_bytes(),a.reg.read_bytes(),va=a.vscroll_a,vb=a.vscroll_b,palette_mode=a.palette_mode)
    for name,(img,stats) in result.items():
        img.save(a.out/f'VDP_plane_{name}_native.png')
        print(name,stats)
    bg=Image.new('RGBA',(320,224),(0,0,0,255))
    bg.alpha_composite(result['A'][0])
    bg.alpha_composite(result['B'][0])
    bg.save(a.out/'VDP_planes_background_foreground_DIAGNOSTIC.png')

if __name__=='__main__':
    main()
