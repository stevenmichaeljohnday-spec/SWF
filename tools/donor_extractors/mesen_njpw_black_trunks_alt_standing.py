#!/usr/bin/env python3
"""Recover NJPW alternate black-trunks standing pose from two original Mesen frames.

Frame 14 has a debugger selection square over the hair, while frame 15 has
unobstructed hair. Pixel-matched rows 114:150 validate +7 horizontal alignment;
only covered rows 90:114 are taken from frame 15. Never paints new sprite art.
"""
import argparse
import hashlib
import json
from pathlib import Path
import numpy as np
from PIL import Image

def checksum(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("frame14",type=Path)
    p.add_argument("frame15",type=Path)
    p.add_argument("out_dir",type=Path)
    args=p.parse_args()
    args.out_dir.mkdir(parents=True,exist_ok=True)
    base=np.array(Image.open(args.frame14).convert("RGB"))
    donor=np.array(Image.open(args.frame15).convert("RGB"))
    if base.shape!=(224,256,3) or donor.shape!=base.shape:
        raise ValueError("Expected native 256x224 Mesen sprite-plane frames")
    # Verify exact registered body pixels before transplanting obstructed hair.
    torso0=base[114:150,15:87]
    torso1=donor[114:150,22:94]
    foreground=np.any(torso0!=[102,102,102],axis=2)
    matched=int(foreground.sum())
    if matched<500 or not np.array_equal(torso0[foreground],torso1[foreground]):
        raise ValueError("Mismatch of original torso pixels; abort")
    fixed=base.copy()
    fixed[90:114,15:87]=donor[90:114,22:94]
    region=fixed[95:198,13:86]
    opaque=np.any(region!=[102,102,102],axis=2)
    ys,xs=np.where(opaque)
    if len(xs)<1000:raise ValueError("Standing body not located")
    rgb=region[ys.min():ys.max()+1,xs.min():xs.max()+1]
    alpha=np.where(np.any(rgb!=[102,102,102],axis=2),255,0).astype(np.uint8)
    image=Image.fromarray(np.dstack([rgb,alpha]),"RGBA")
    outfile=args.out_dir/"NJPW_black_trunks_alt_standing_original_pixels.png"
    image.save(outfile)
    manifest={
        "source_game":"Shin Nihon Pro Wrestling (Japan), SNES 1993",
        "pose":"alternate standing",
        "wrestler_identity":"unknown",
        "new_distinct_wrestler":False,
        "file_name":outfile.name,"dimensions":list(image.size),
        "source_frames":[args.frame14.name,args.frame15.name],
        "source_sha256":[checksum(args.frame14),checksum(args.frame15)],
        "head_patch_rows":[90,114],"source_x_shift":7,
        "registered_matching_opaque_pixels":matched,
        "registered_mismatching_opaque_pixels":0,
        "output_sha256":checksum(outfile),
        "classification":"original-source-pixel composite; not a pristine single frame",
    }
    (args.out_dir/"manifest.json").write_text(json.dumps(manifest,indent=2)+"\n")
    print(json.dumps(manifest,indent=2))

if __name__=="__main__":main()
