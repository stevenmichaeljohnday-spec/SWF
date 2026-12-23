#!/usr/bin/env python3
"""Reproduce two clean, authentic NJPW wrestler standing bodies from Mesen captures.

Input files are 256x224 original pixel planes from Mesen Sprite Viewer.
No interpolation, palette remapping, AI synthesis, or hand-painted pixels.
"""
from pathlib import Path
import argparse,hashlib,json
from PIL import Image
ROI={
    'NJPW_blue_singlet_standing.png':('capture_004.png',(139,105,185,191)),
    'NJPW_purple_suit_standing.png':('capture_037.png',(135,104,170,192)),
}
def main():
 ap=argparse.ArgumentParser(description=__doc__)
 ap.add_argument('source_directory',type=Path)
 ap.add_argument('output_directory',type=Path)
 args=ap.parse_args()
 args.output_directory.mkdir(parents=True,exist_ok=True)
 result=[]
 for name,(source,box) in ROI.items():
  inp=args.source_directory/source
  original=Image.open(inp).convert('RGB')
  if original.size!=(256,224):raise ValueError('Expected native Mesen pixel-plane screenshot: '+str(inp))
  image=original.crop(box).convert('RGBA')
  pixels=image.load()
  for y in range(image.height):
   for x in range(image.width):
    if pixels[x,y][:3]==(102,102,102):pixels[x,y]=(0,0,0,0)
  if image.getchannel('A').getbbox()!=(0,0,image.width,image.height):
   raise ValueError('Source crop edges do not contain full figure: '+name)
  dest=args.output_directory/name;image.save(dest)
  result.append({'file':name,'source':source,'source_roi':box,
      'dimensions':image.size,'source_sha256':hashlib.sha256(inp.read_bytes()).hexdigest(),
      'png_sha256':hashlib.sha256(dest.read_bytes()).hexdigest(),
      'identity':'source body; naming requires game intro corroboration'})
 (args.output_directory/'manifest.json').write_text(json.dumps(result,indent=2)+'\n')
 print(json.dumps(result,indent=2))
if __name__=='__main__':main()
