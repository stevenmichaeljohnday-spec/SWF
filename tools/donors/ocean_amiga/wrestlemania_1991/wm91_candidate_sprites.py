#!/usr/bin/env python3
"""Amiga WWF WrestleMania (1991) SOURCE PIXELS ONLY: candidate sprite composites.
These upper/lower pairings and palette assignment have not been verified
against original 68000 game animation and palette tables.
Usage:
 python wm91_candidate_sprites.py --disk1 Disk.1 --bank bank0.bin --bank bank1.bin \
   --bank bank2.bin --bank bank3.bin --out output/
Inputs must be independently verified original 91032-byte decrunched Disk2 banks.
"""
import argparse
import csv
import hashlib
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw

PHASE=24
W=32
H=36
PARTS=158
PALETTE_OFFSET=0x36bc
UPPER=(70,71,79,81,86,93)
LOWER=(20,)*6
POSES=("upright_guard","guard_alternative","back_guard",
       "side_idle","leaning_guard","arms_extended")

def decode(data):
    if len(data)!=91032:
        raise ValueError("expected original 91032-byte Disk2 block")
    bits=np.unpackbits(np.frombuffer(data[PHASE:],dtype=np.uint8).reshape(
        PARTS,H,4,4),axis=3,bitorder="big")
    out=np.zeros((PARTS,H,W),dtype=np.uint8)
    for plane in range(4):
        out|=bits[:,:,plane,:]<<plane
    return out

def palette(disk):
    data=disk.read_bytes()
    values=[int.from_bytes(data[PALETTE_OFFSET+i:PALETTE_OFFSET+i+2],"big")
            for i in range(0,32,2)]
    if len(values)!=16 or any(x>0xfff for x in values):
        raise ValueError("palette source is invalid")
    rgb=[(((x>>8)&15)*17,((x>>4)&15)*17,(x&15)*17) for x in values]
    return [v for p in rgb for v in p]+[0]*(768-48)

def join(top,feet):
    result=np.zeros((69,W),dtype=np.uint8)
    result[:H]=top
    dst=result[33:]
    dst[feet!=0]=feet[feet!=0]
    return result

def main():
    a=argparse.ArgumentParser()
    a.add_argument("--disk1",type=Path,required=True)
    a.add_argument("--bank",type=Path,action="append",required=True)
    a.add_argument("--out",type=Path,required=True)
    args=a.parse_args()
    if len(args.bank)!=4:
        raise SystemExit("four original recovered banks required")
    args.out.mkdir(parents=True,exist_ok=True)
    colors=palette(args.disk1)
    sheet=Image.new("RGB",(990,920),(17,19,26))
    d=ImageDraw.Draw(sheet)
    with (args.out/"sprite_compositing_audit.csv").open("w",newline="") as f:
        writer=csv.writer(f)
        writer.writerow(("bank","pose","upper_part","lower_part","overlap",
                         "pixel_sha256","status"))
        for bank,source in enumerate(args.bank):
            parts=decode(source.read_bytes())
            for i,(name,upper,lower) in enumerate(zip(POSES,UPPER,LOWER)):
                frame=join(parts[upper],parts[lower])
                im=Image.fromarray(frame,mode="P")
                im.putpalette(colors)
                filename=args.out/f"wm91_bank{bank:02d}_{name}_SOURCE_PIXEL_CANDIDATE.png"
                im.save(filename,transparency=0,optimize=False)
                writer.writerow((bank,name,upper,lower,3,
                                hashlib.sha256(frame.tobytes()).hexdigest(),
                                "source-pixels-real__assembly-and-palette-provisional"))
                view=im.convert("RGBA").resize((96,207),Image.Resampling.NEAREST)
                x=i*165+26;y=bank*230+15
                sheet.paste(view,(x,y),view)
                d.text((i*165+5,bank*230+1),f"Bank {bank} / {name}",
                       fill=(224,233,242))
    sheet.save(args.out/"WM91_SOURCE_DERIVED_24_POSES_CONTACT.png")
    print("SWF_WM91_SOURCE_PIXEL_COMPOSITES_PASS count=24")

if __name__=="__main__":
    main()
