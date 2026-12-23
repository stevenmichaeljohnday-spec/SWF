#!/usr/bin/env python3
"""Extract an isolated original-color RGBA SNES figure from a 256x224 Mesen sprite-plane frame.

The crop copies source pixels verbatim; no AI, resizing or generated character pixels.
The 102,102,102 Mesen canvas alone becomes transparent. Use this only for
captures without overlapping sprites or selection overlays inside the ROI.
"""
import argparse
from pathlib import Path
import json, hashlib
from PIL import Image
import numpy as np

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("source", type=Path)
    ap.add_argument("output", type=Path)
    ap.add_argument("--roi", nargs=4, type=int, metavar=("X0","Y0","X1","Y1"), required=True)
    args = ap.parse_args()
    src = np.asarray(Image.open(args.source).convert("RGB"))
    if src.shape != (224,256,3):
        raise ValueError(f"Expected native 256x224 capture, received {src.shape}")
    x0,y0,x1,y1=args.roi
    if not (0<=x0<x1<=256 and 0<=y0<y1<=224):
        raise ValueError("ROI out of native sprite-plane bounds")
    crop=src[y0:y1,x0:x1]
    visible=np.any(crop!=(102,102,102),axis=2)
    ys,xs=np.where(visible)
    if len(xs)<100:
        raise ValueError("No plausible body in source ROI")
    bx0,by0,bx1,by1=xs.min(),ys.min(),xs.max()+1,ys.max()+1
    rgb=crop[by0:by1,bx0:bx1]
    alpha=np.where(np.all(rgb==(102,102,102),axis=2),0,255).astype(np.uint8)
    body=Image.fromarray(np.dstack([rgb,alpha]),"RGBA")
    args.output.parent.mkdir(parents=True,exist_ok=True)
    body.save(args.output)
    check=np.asarray(body)
    expected=src[y0+by0:y0+by1,x0+bx0:x0+bx1]
    if not np.array_equal(check[alpha==255,:3],expected[alpha==255]):
        raise AssertionError("Rendered pixels do not match original source")
    record={
        "source":args.source.name,"source_sha256":digest(args.source),
        "output":args.output.name,"output_sha256":digest(args.output),
        "native_crop_bbox":[int(x0+bx0),int(y0+by0),int(x0+bx1),int(y0+by1)],
        "native_size":list(body.size),"opaque_pixel_count":int(np.sum(alpha==255)),
        "provenance":"native sprite-plane, original RGB pixels, no repainting",
        "identity":"not established"
    }
    args.output.with_suffix(".json").write_text(json.dumps(record,indent=2)+"\n")
    print(json.dumps(record,indent=2))

if __name__=="__main__":
    main()
