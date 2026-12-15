#!/usr/bin/env python3
"""CP10: recover source-pixel Japanese standing/body views from native Mesen captures."""
from pathlib import Path
from PIL import Image
import numpy as np,hashlib,json,argparse
SOURCES=[
 ("NJPW_red_pants_bare_torso_source_pixels","104.png",(145,65,242,210),"bare torso red pants, running; identity not verified"),
 ("NJPW_yellow_trunks_bare_torso_idle_source_pixels","063.png",(90,70,195,210),"yellow trunks, upright standing; previously seen character")
]
def main():
 p=argparse.ArgumentParser(description=__doc__)
 p.add_argument("source_folder",type=Path)
 p.add_argument("output_folder",type=Path)
 a=p.parse_args();a.output_folder.mkdir(parents=True,exist_ok=True)
 manifest=[]
 for name,file,(l,t,r,b),note in SOURCES:
  src=a.source_folder/file
  image=Image.open(src).convert("RGB")
  if image.size!=(256,224):raise ValueError("Expected 256x224 SNES Mesen frame")
  arr=np.asarray(image)[t:b,l:r]
  fg=np.any(arr!=[102,102,102],axis=2)
  yy,xx=np.where(fg)
  if len(xx)<300:raise ValueError("Body missing from "+file)
  x0,x1=int(xx.min()),int(xx.max())+1;y0,y1=int(yy.min()),int(yy.max())+1
  rgb=arr[y0:y1,x0:x1].copy()
  alpha=np.where(np.any(rgb!=[102,102,102],axis=2),255,0).astype("uint8")
  dst=a.output_folder/(name+".png")
  Image.fromarray(np.dstack((rgb,alpha)),"RGBA").save(dst)
  sha=lambda q:hashlib.sha256(q.read_bytes()).hexdigest()
  manifest.append(dict(name=name,source=file,source_sha256=sha(src),output_sha256=sha(dst),
   bbox_native=[l+x0,t+y0,l+x1,t+y1],size=list(Image.open(dst).size),
   description=note,identity_verified=False,new_distinct_wrestler=False))
 (a.output_folder/"manifest.json").write_text(json.dumps(manifest,indent=2)+"\n")
 print(json.dumps(manifest,indent=2))
if __name__=="__main__":main()
