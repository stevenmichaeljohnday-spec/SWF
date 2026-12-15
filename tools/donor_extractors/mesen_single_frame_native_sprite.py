#!/usr/bin/env python3
"""Extract a single original-colour body from a 2x Mesen 2 Sprite Viewer capture.

Operates on native SNES pixels. Does not rescale source art except undoing
Mesen's exact 2x viewport scaling. Viewer background becomes transparent.
Wrestler identity must be established separately from game evidence.
"""
import argparse,hashlib,json
from pathlib import Path
from PIL import Image
VIEWPORT=(294,37,806,485)
GREY=(102,102,102)
def main():
 p=argparse.ArgumentParser(description=__doc__)
 p.add_argument('capture',type=Path)
 p.add_argument('output',type=Path)
 p.add_argument('--roi',type=int,nargs=4,required=True,metavar=('L','T','R','B'))
 args=p.parse_args()
 screenshot=Image.open(args.capture).convert('RGB')
 if screenshot.size!=(1280,900):
  raise ValueError('This calibrated viewport requires a 1280x900 Mesen capture')
 original=screenshot.crop(VIEWPORT).resize((256,224),Image.Resampling.NEAREST)
 l,t,r,b=args.roi
 if not (0<=l<r<=256 and 0<=t<b<=224):raise ValueError('ROI outside native sprite plane')
 sprite=original.crop((l,t,r,b)).convert('RGBA')
 pix=sprite.load()
 for y in range(sprite.height):
  for x in range(sprite.width):
   if pix[x,y][:3]==GREY:pix[x,y]=(0,0,0,0)
 bounds=sprite.getchannel('A').getbbox()
 if not bounds:raise ValueError('No original sprite pixels in ROI')
 sprite=sprite.crop(bounds)
 args.output.parent.mkdir(parents=True,exist_ok=True)
 sprite.save(args.output)
 manifest={'source_capture':args.capture.name,
  'source_sha256':hashlib.sha256(args.capture.read_bytes()).hexdigest(),
  'native_roi':[l,t,r,b], 'output_size':list(sprite.size),
  'transparent_background':True,'artistic_redraw':False,
  'output_sha256':hashlib.sha256(args.output.read_bytes()).hexdigest(),
  'wrestler_identity':'not verified by capture alone'}
 args.output.with_suffix('.manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
 print(json.dumps(manifest,indent=2))
if __name__=='__main__':main()
