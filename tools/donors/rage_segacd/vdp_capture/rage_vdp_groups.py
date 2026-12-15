#!/usr/bin/env python3
"""Separate nearby Sega CD VDP sprite parts into actual-pixel candidate transparent PNGs.
This is proximity grouping, NOT automatic wrestler identity detection.
"""
import argparse
import json
from pathlib import Path
from rage_vdp_capture import parse_sat,compose

def box(s):
    return (s["x"],s["y"],s["x"]+s["width_tiles"]*8,s["y"]+s["height_tiles"]*8)

def near(a,b,gap):
    a=box(a);b=box(b)
    return a[0]<=b[2]+gap and b[0]<=a[2]+gap and a[1]<=b[3]+gap and b[1]<=a[3]+gap

def groups(sprites,gap=12):
    if gap<0:raise ValueError("gap cannot be negative")
    parents=list(range(len(sprites)))
    def root(i):
        while parents[i]!=i:
            parents[i]=parents[parents[i]]
            i=parents[i]
        return i
    def join(i,j):
        a=root(i);b=root(j)
        if a!=b:parents[b]=a
    for i,a in enumerate(sprites):
        for j in range(i+1,len(sprites)):
            if near(a,sprites[j],gap):join(i,j)
    result={}
    for i,s in enumerate(sprites):
        result.setdefault(root(i),[]).append(s)
    return sorted(result.values(),key=lambda g:min(s["x"] for s in g))

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--vram",type=Path,required=True)
    p.add_argument("--cram",type=Path,required=True)
    p.add_argument("--sat",type=lambda s:int(s,0),required=True)
    p.add_argument("--gap",type=int,default=12)
    p.add_argument("--width",type=int,default=320)
    p.add_argument("--height",type=int,default=224)
    p.add_argument("--out",type=Path,required=True)
    args=p.parse_args()
    vram=args.vram.read_bytes();cram=args.cram.read_bytes()
    found=groups(parse_sat(vram,args.sat),args.gap)
    args.out.mkdir(parents=True,exist_ok=True)
    manifest=[]
    for i,group in enumerate(found):
        image=compose(vram,cram,group,args.width,args.height)
        bbox=image.getbbox()
        filename=f"candidate_{i+1:02d}.png" if bbox else None
        if bbox:image.crop(bbox).save(args.out/filename)
        manifest.append({"filename":filename,"original_screen_bounds":bbox,
                         "hardware_sprite_indices":[s["index"] for s in group],
                         "wrestler_identity_verified":False})
    (args.out/"candidate_manifest.json").write_text(json.dumps({
        "source":"actual emulator VDP snapshot, not speculative CHR TAB layout",
        "status":"unverified character identity and cluster boundaries",
        "groups":manifest},indent=2)+"\n")
    print(len(found),"spatial candidates created. None is visually verified yet.")
if __name__=="__main__":main()
