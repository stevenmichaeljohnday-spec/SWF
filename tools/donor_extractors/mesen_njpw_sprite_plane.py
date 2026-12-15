#!/usr/bin/env python3
"""Extract authentic colour NJPW SNES figures from native Mesen sprite-plane PNGs."""
from pathlib import Path
from PIL import Image
import argparse, hashlib, json
FIGURES = [
 ('dark_spiked_attire','njpw_frame_12.png',(17,92,77,199),'entrance pose'),
 ('black_silver_attire','njpw_more_20.png',(91,104,144,197),'standing / idle-like'),
 ('black_orange_attire','njpw_more_03.png',(178,100,230,199),'walking / entrance'),
 ('white_top_yellow_trunks','njpw_third_14.png',(25,101,74,197),'standing / idle-like'),
 ('bare_torso_yellow_trunks','njpw_third_29.png',(118,101,168,197),'standing / idle-like'),
]
def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source_dir',type=Path,help='directory containing Mesen 256x224 frame PNGs')
    parser.add_argument('output_dir',type=Path)
    args=parser.parse_args()
    args.output_dir.mkdir(parents=True,exist_ok=True)
    manifest=[]
    for name,source,roi,pose in FIGURES:
        frame=Image.open(args.source_dir/source).convert('RGB')
        if frame.size!=(256,224):raise ValueError(f'{source}: expected native 256x224 sprite plane, got {frame.size}')
        crop=frame.crop(roi).convert('RGBA')
        pixels=crop.load()
        for y in range(crop.height):
            for x in range(crop.width):
                if pixels[x,y][:3]==(102,102,102): pixels[x,y]=(0,0,0,0)
        bounds=crop.getchannel('A').getbbox()
        if bounds is None:raise ValueError(f'{source}: empty body region')
        crop=crop.crop(bounds)
        dest=args.output_dir/(name+'.png');crop.save(dest)
        manifest.append(dict(name=name,source_frame=source,roi=roi,pose=pose,dimensions=crop.size,sha256=hashlib.sha256(dest.read_bytes()).hexdigest()))
    (args.output_dir/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
    print('Exported',len(manifest),'source-body candidates')
if __name__=='__main__':main()
