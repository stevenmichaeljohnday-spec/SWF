#!/usr/bin/env python3
"""SNES Mesen native Sprite RAM frame to transparent wrestler PNG (source pixels only)."""
import argparse,hashlib,json
from pathlib import Path
import numpy as np
from PIL import Image
def main():
 p=argparse.ArgumentParser(description=__doc__)
 p.add_argument('source',type=Path,help='256x224 RGB PNG from Mesen native Sprite RAM viewer')
 p.add_argument('output',type=Path)
 p.add_argument('--roi',type=int,nargs=4,required=True,metavar=('LEFT','TOP','RIGHT','BOTTOM'))
 a=p.parse_args()
 im=Image.open(a.source).convert('RGB')
 if im.size !=(256,224):raise ValueError('Expected native 256x224 SNES frame')
 l,t,r,b=a.roi
 if not (0<=l<r<=256 and 0<=t<b<=224):raise ValueError('Invalid ROI')
 pix=np.array(im)[t:b,l:r]
 mask=np.any(pix!=(102,102,102),axis=2)
 ys,xs=np.where(mask)
 if len(xs)<500:raise ValueError('Missing figure in ROI')
 x0,y0,x1,y1=int(xs.min()),int(ys.min()),int(xs.max()+1),int(ys.max()+1)
 rgb=pix[y0:y1,x0:x1]
 alpha=np.where(np.any(rgb!=(102,102,102),axis=2),255,0).astype(np.uint8)
 dest=Image.fromarray(np.dstack([rgb,alpha]),'RGBA')
 a.output.parent.mkdir(parents=True,exist_ok=True);dest.save(a.output)
 sha=lambda path:hashlib.sha256(path.read_bytes()).hexdigest()
 manifest={'source':str(a.source),'source_sha256':sha(a.source),'output_sha256':sha(a.output),
  'native_bbox':[l+x0,t+y0,l+x1,t+y1],'size':list(dest.size),'redrawn':False,'name_verified':False}
 a.output.with_suffix('.manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
 print(json.dumps(manifest,indent=2))
if __name__=='__main__':main()
