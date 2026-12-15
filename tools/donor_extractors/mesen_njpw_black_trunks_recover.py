#!/usr/bin/env python3
"""Recover genuine NJPW standing pixels from two adjacent Mesen sprite-plane frames.

Two source screenshots share an identical torso, but the Mesen selected-sprite
outline crosses the head in the first. Correct the covered head using the
corresponding original pixels from the adjacent screenshot. No generated pixels.
The resulting image is a source-pixel composite, not a pristine single frame.
"""
import argparse
import hashlib
import json
from pathlib import Path
import numpy as np
from PIL import Image

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("frame16", type=Path)
    ap.add_argument("frame17", type=Path)
    ap.add_argument("out", type=Path)
    args = ap.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    a = np.array(Image.open(args.frame16).convert("RGB"))
    b = np.array(Image.open(args.frame17).convert("RGB"))
    if a.shape != (224,256,3) or b.shape != (224,256,3):
        raise ValueError("Expected original 256x224 Mesen sprite-plane frames")
    x0,y0,x1,y1 = 46,95,91,193
    p = a[y0:y1,x0:x1].copy()
    q = b[y0:y1,x0+7:x1+7].copy()
    if not np.array_equal(p[114-y0:145-y0], q[114-y0:145-y0]):
        raise ValueError("Torso mismatch; refuse to combine unmatched source pixels")
    p[:114-y0] = q[:114-y0]
    alpha = np.where(np.all(p == (102,102,102), axis=2), 0, 255).astype(np.uint8)
    rgba = np.dstack((p,alpha))
    sprite = Image.fromarray(rgba,"RGBA")
    box = sprite.getchannel("A").getbbox()
    if box is None:
        raise ValueError("Empty sprite")
    sprite = sprite.crop(box)
    dest = args.out / "NJPW_black_trunks_standing_recovered.png"
    sprite.save(dest)
    record = {
        "source_rom": "Shin Nihon Pro Wrestling - Chou Senshi in Tokyo Dome - Fantastic Story (Japan).sfc",
        "original_frame": args.frame16.name,
        "overlay_correction_frame": args.frame17.name,
        "original_roi": [x0,y0,x1,y1],
        "source_frame_horizontal_offset": 7,
        "head_replaced_rows": [95,114],
        "pixel_identical_torso_rows": [114,145],
        "dimensions": list(sprite.size),
        "source_sha256": [sha(args.frame16),sha(args.frame17)],
        "png_sha256": sha(dest),
        "wrestler_name": "unverified",
        "status": "original-pixel composite; not a single-frame export"
    }
    (args.out/"black_trunks_manifest.json").write_text(json.dumps(record,indent=2)+"\n")
    print(json.dumps(record,indent=2))

if __name__ == "__main__":
    main()
