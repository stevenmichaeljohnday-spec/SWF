#!/usr/bin/env python3
"""Reconstruct Mega Drive / Sega CD sprite layers from captured hardware VDP VRAM/CRAM.
Requires an actual *running-game* capture: 65536-byte VRAM, 128-byte CRAM, and
VDP register-5-derived SAT address. Does not interpret Rage CHR/TAB directly.
"""
import argparse
import json
from pathlib import Path
from PIL import Image

VRAM_SIZE=65536
CRAM_SIZE=128

def u16(b,i):
    return (b[i]<<8)|b[i+1]

def decode_palette(cram):
    if len(cram)!=CRAM_SIZE:
        raise ValueError("CRAM dump must be exactly 128 bytes")
    out=[]
    for i in range(64):
        v=u16(cram,i*2)
        r=(v>>1)&7;g=(v>>5)&7;b=(v>>9)&7
        out.append((round(r*255/7),round(g*255/7),round(b*255/7),255))
    return out

def parse_sat(vram,base,max_sprites=80):
    if len(vram)!=VRAM_SIZE:
        raise ValueError("VRAM dump must be exactly 65536 bytes")
    if not 0<=base<VRAM_SIZE or base%512:
        raise ValueError("SAT base must be 0x200-aligned")
    if not 1<=max_sprites<=80:raise ValueError("max_sprites must be 1..80")
    sprites=[];visited=set();index=0
    while index not in visited and len(sprites)<max_sprites:
        visited.add(index)
        at=base+index*8
        if at+8>VRAM_SIZE:raise ValueError("SAT entry outside VRAM")
        y=(u16(vram,at)&1023)-128
        size=vram[at+2]
        link=vram[at+3]&127
        attr=u16(vram,at+4)
        x=(u16(vram,at+6)&1023)-128
        sprites.append({
            "index":index,"x":x,"y":y,
            "width_tiles":((size>>2)&3)+1,
            "height_tiles":(size&3)+1,
            "next":link,"tile_index":attr&2047,
            "palette":(attr>>13)&3,
            "hflip":bool(attr&0x0800),
            "vflip":bool(attr&0x1000),
            "priority":bool(attr&0x8000)})
        if link==0:break
        index=link
    return sprites

def compose(vram,cram,sprites,width=320,height=224):
    palette=decode_palette(cram)
    image=Image.new("RGBA",(width,height))
    pixels=image.load()
    # First linked sprite has the highest overlap priority.
    for s in reversed(sprites):
        w=s["width_tiles"];h=s["height_tiles"]
        for cx in range(w):
            for cy in range(h):
                sc=w-1-cx if s["hflip"] else cx
                sr=h-1-cy if s["vflip"] else cy
                # Hardware sprite patterns are vertical/column-major.
                tile=(s["tile_index"]+sc*h+sr)&2047
                offset=tile*32
                for py in range(8):
                    yy=s["y"]+cy*8+py
                    if not 0<=yy<height:continue
                    sy=7-py if s["vflip"] else py
                    for px in range(8):
                        xx=s["x"]+cx*8+px
                        if not 0<=xx<width:continue
                        sx=7-px if s["hflip"] else px
                        packed=vram[offset+sy*4+sx//2]
                        ci=(packed>>4) if sx%2==0 else (packed&15)
                        if ci:pixels[xx,yy]=palette[s["palette"]*16+ci]
    return image

def extract_crops(image,items,out):
    result=[]
    for item in items:
        parts=item.split(",")
        if len(parts)!=5:raise ValueError("Crop needs NAME,X,Y,WIDTH,HEIGHT")
        name=parts[0]
        if not name or not all(c.isalnum() or c in "_-" for c in name):
            raise ValueError("Invalid crop name")
        x,y,w,h=map(int,parts[1:])
        if x<0 or y<0 or w<1 or h<1 or x+w>image.width or y+h>image.height:
            raise ValueError("Invalid crop bounds")
        cropped=image.crop((x,y,x+w,y+h))
        bounds=cropped.getbbox()
        if bounds:
            cropped.crop(bounds).save(out/(name+".png"))
        result.append({"name":name,"region":[x,y,w,h],"opaque_bounds":bounds,
                       "export":name+".png" if bounds else None})
    return result

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--vram",type=Path,required=True)
    p.add_argument("--cram",type=Path,required=True)
    p.add_argument("--sat",type=lambda s:int(s,0),required=True)
    p.add_argument("--out",type=Path,required=True)
    p.add_argument("--width",type=int,default=320)
    p.add_argument("--height",type=int,default=224)
    p.add_argument("--max-sprites",type=int,default=80)
    p.add_argument("--crop",action="append",default=[])
    args=p.parse_args()
    if not 1<=args.width<=512 or not 1<=args.height<=512:
        p.error("screen dimensions must be in range 1..512")
    vram=args.vram.read_bytes();cram=args.cram.read_bytes()
    sprites=parse_sat(vram,args.sat,args.max_sprites)
    result=compose(vram,cram,sprites,args.width,args.height)
    args.out.mkdir(parents=True,exist_ok=True)
    result.save(args.out/"VDP_original_sprite_layers.png")
    cropped=extract_crops(result,args.crop,args.out)
    manifest={"capture_type":"Sega VDP hardware sprite reconstruction",
              "standing_verified":False,
              "palette":"raw CRAM indices expanded 3-bit to 8-bit per RGB channel",
              "sat_base":hex(args.sat),
              "sprite_entries":sprites,"regions":cropped}
    (args.out/"capture_manifest.json").write_text(json.dumps(manifest,indent=2)+"\n")
    print(len(sprites),"linked entries rendered;",len(cropped),"crop definitions")
if __name__=="__main__":
    main()
