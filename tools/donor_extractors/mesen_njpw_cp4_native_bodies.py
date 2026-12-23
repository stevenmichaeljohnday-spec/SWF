#!/usr/bin/env python3
"""Export authentic NJPW 1993 SNES bodies from captured Mesen Sprite Viewer frames.

PNG sources are archived in SWF_Japan_Donor_16_Bodies_CP4.zip.
Only original source pixels are used; no generated or interpolated artwork.
"""
import argparse, hashlib, json
from pathlib import Path
from PIL import Image

BACKGROUND = (102,102,102)
CAPTURES = [
  ("capture_004.png", (139,105,185,191), "NJPW_blue_singlet_standing.png", "standing"),
  ("capture_037.png", (135,104,170,192), "NJPW_purple_suit_standing.png", "standing"),
  ("yellow_green_original_mesen_screen.png", (164,113,199,191), "NJPW_yellow_green_trunks_body.png", "entrance/walking"),
]

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("source_dir",type=Path)
    p.add_argument("output_dir",type=Path)
    args=p.parse_args()
    args.output_dir.mkdir(parents=True,exist_ok=True)
    manifest=[]
    for filename,roi,name,pose in CAPTURES:
        source=args.source_dir/filename
        frame=Image.open(source).convert("RGB")
        if filename=="yellow_green_original_mesen_screen.png":
            if frame.size!=(1280,900):
                raise ValueError("Expected verified 1280x900 Mesen screen screenshot")
            frame=frame.crop((294,37,806,485)).resize((256,224),Image.Resampling.NEAREST)
        elif frame.size!=(256,224):
            raise ValueError("Expected original 256x224 sprite-plane capture")
        crop=frame.crop(roi).convert("RGBA")
        for y in range(crop.height):
            for x in range(crop.width):
                if crop.getpixel((x,y))[:3]==BACKGROUND:
                    crop.putpixel((x,y),(0,0,0,0))
        if crop.getchannel("A").getbbox()!=(0,0,crop.width,crop.height):
            raise ValueError(f"Crop bounds do not exactly match wrestler: {name}")
        path=args.output_dir/name
        crop.save(path)
        manifest.append({
            "file":name, "source":filename, "source_roi":list(roi),
            "size":list(crop.size), "pose":pose,"identity":"unverified",
            "source_sha256":hashlib.sha256(source.read_bytes()).hexdigest(),
            "output_sha256":hashlib.sha256(path.read_bytes()).hexdigest()
        })
    (args.output_dir/"cp4_manifest.json").write_text(json.dumps(manifest,indent=2)+"\n")
    print(f"Recovered {len(manifest)} source-derived RGBA figures")

if __name__=="__main__":
    main()
