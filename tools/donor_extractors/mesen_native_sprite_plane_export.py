#!/usr/bin/env python3
"""Export a full-colour native-resolution standing sprite from a saved 256x224 Mesen Sprite RAM plane."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import json
import numpy as np
from PIL import Image

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('source',type=Path,help='256x224 Mesen Sprite Viewer pixel plane PNG')
    p.add_argument('destination',type=Path,help='transparent original-resolution PNG')
    p.add_argument('--roi',nargs=4,type=int,default=[0,30,70,224],metavar=('X1','Y1','X2','Y2'))
    a=p.parse_args()
    plane=Image.open(a.source).convert('RGB')
    if plane.size != (256,224):raise ValueError('Expected true native SNES 256x224 viewer plane')
    x1,y1,x2,y2=a.roi
    if not 0<=x1<x2<=256 or not 0<=y1<y2<=224:raise ValueError('Invalid ROI')
    rgb=np.asarray(plane)[y1:y2,x1:x2]
    mask=np.any(rgb!=(102,102,102),axis=2)
    ys,xs=np.where(mask)
    if len(xs)<500:raise ValueError('No complete standing wrestler in ROI')
    rgb=rgb[ys.min():ys.max()+1,xs.min():xs.max()+1]
    mask=np.any(rgb!=(102,102,102),axis=2)
    rgba=np.dstack([rgb,np.where(mask,255,0).astype(np.uint8)])
    out=Image.fromarray(rgba,'RGBA')
    a.destination.parent.mkdir(parents=True,exist_ok=True)
    out.save(a.destination)
    digest=lambda f:sha256(f.read_bytes()).hexdigest()
    m={'source_frame':a.source.name,'source_frame_sha256':digest(a.source),
       'ROI':[x1,y1,x2,y2],'output_file':a.destination.name,
       'output_SHA256':digest(a.destination),'native_dimensions':list(out.size),
       'source_pixel_only':True,'generated_pixels':False,
       'character_identity':'requires separate named in-game evidence'}
    a.destination.with_suffix('.manifest.json').write_text(json.dumps(m,indent=2)+'\n')
    print(json.dumps(m,indent=2))
if __name__=='__main__':main()
