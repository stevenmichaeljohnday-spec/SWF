#!/usr/bin/env python3
"""Recover CP447 approved 1989 Treatment D 1x art from user-provided 4x pixel trial sheets.
Place SWF_Hogan_palette_trials.png / SWF_Andre_palette_trials.png in ../evidence.
No interpolation, recolouring, regeneration or screenshot OCR. Actor pixels stay private.
"""
from pathlib import Path
from PIL import Image
import hashlib,json

ROOT=Path(__file__).resolve().parents[1]
SOURCE=ROOT/'evidence'
PRIVATE=ROOT/'private/treatment_d_reference'
BACKDROP=(25,27,36)


def recover():
 PRIVATE.mkdir(parents=True,exist_ok=True)
 meta={}
 for actor,dim,top in [('Hogan',(54,106),126),('Andre',(56,118),78)]:
  shot_path=SOURCE/f'SWF_{actor}_palette_trials.png'
  shot=Image.open(shot_path).convert('RGB')
  variants={}
  for stage,left in [('A',22),('B',282),('C',542),('D',802)]:
   im=Image.new('RGBA',dim,(0,0,0,0));dst=im.load()
   for y in range(dim[1]):
    for x in range(dim[0]):
     block=shot.crop((left+4*x,top+4*y,left+4*x+4,top+4*y+4))
     pixels=list(block.getdata())
     if any(c!=pixels[0] for c in pixels):
      raise ValueError(f'pixel grid not exact: {actor} {stage} {x},{y}')
     c=pixels[0]
     dst[x,y]=(0,0,0,0) if c==BACKDROP else (*c,255)
   im.save(PRIVATE/f'{actor}_{stage}.png')
   variants[stage]=list(im.getdata())
  mask_changes=sum((p[3]>0)!=(q[3]>0) for p,q in zip(variants['C'],variants['D']))
  edits=sum(p!=q for p,q in zip(variants['C'],variants['D']))
  expected=5 if actor=='Hogan' else 33
  if edits!=expected or mask_changes:
   raise ValueError(f'unexpected reference: {actor} {edits} edits {mask_changes} silhouette changes')
  meta[actor]={'dimensions':list(dim),'sheet_sha256':hashlib.sha256(shot_path.read_bytes()).hexdigest(),
    'reference_4x_origin':[802,top],'C_to_D_pixel_edits':edits,'alpha_silhouette_edits':mask_changes,
    'approved_D_png_sha256':hashlib.sha256((PRIVATE/f'{actor}_D.png').read_bytes()).hexdigest()}
 (PRIVATE/'REFERENCE_AUDIT.json').write_text(json.dumps(meta,indent=2))
 print(json.dumps(meta,indent=2))

if __name__=='__main__':recover()
