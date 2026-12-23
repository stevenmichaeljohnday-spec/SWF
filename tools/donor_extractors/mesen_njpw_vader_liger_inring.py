#!/usr/bin/env python3
"""CP11: recover named Vader and Liger in-ring original-colour PNGs.

Input is the untouched 1280x900 Mesen Sprite Viewer capture showing Vader
and Liger in the same active match. Exports SNES native 1x pixels and optionally
removes only the game's uniform, source-drawn floor shadow.
Requires Pillow. No generated/repainted artwork; no game ROM edits.
"""
import argparse
import hashlib
import json
from pathlib import Path
from PIL import Image

VIEWPORT = (294,37,806,485)
GREY = (102,102,102)
SHADOW = (41,41,41)
FIGURES = (
    ("NJPW_Big_Van_Vader_in_ring", (30,71,85,165), 189),
    ("NJPW_Jushin_Thunder_Liger_in_ring", (167,80,228,166), 177),
)
def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("mesen_screenshot",type=Path)
    ap.add_argument("output_dir",type=Path)
    args=ap.parse_args()
    args.output_dir.mkdir(parents=True,exist_ok=True)
    screenshot=Image.open(args.mesen_screenshot).convert("RGB")
    if screenshot.size!=(1280,900):
        raise ValueError("This source-capture calibration requires 1280x900")
    plane=screenshot.crop(VIEWPORT).resize((256,224),Image.Resampling.NEAREST)
    manifest=[]
    for stem,roi,expected_shadow in FIGURES:
        img=plane.crop(roi).convert("RGBA")
        px=img.load()
        for y in range(img.height):
            for x in range(img.width):
                if px[x,y][:3]==GREY: px[x,y]=(0,0,0,0)
        bbox=img.getchannel("A").getbbox()
        if not bbox:raise ValueError("Empty sprite "+stem)
        img=img.crop(bbox)
        original=args.output_dir/(stem+"_standing_native.png")
        img.save(original)
        body=img.copy();pix=body.load();removed=0
        for y in range(body.height):
            for x in range(body.width):
                if pix[x,y]==(*SHADOW,255):
                    pix[x,y]=(0,0,0,0);removed+=1
        if removed!=expected_shadow:
            raise ValueError(f"{stem}: floor-shadow count {removed} != {expected_shadow}")
        final=args.output_dir/(stem+"_standing_BODY_ONLY.png")
        body.save(final)
        manifest.append({"name":stem,"source_roi":roi,"native_size":body.size,
                         "source_png_sha256":digest(args.mesen_screenshot),
                         "original_sha256":digest(original),"body_sha256":digest(final),
                         "floor_shadow_pixels_removed":removed,
                         "generated_pixel_count":0,"wrestler_identified_by":"VADER vs LIGER original match HUD"})
    (args.output_dir/"manifest.json").write_text(json.dumps(manifest,indent=2)+"\n")
    print(json.dumps(manifest,indent=2))
if __name__=="__main__":main()
