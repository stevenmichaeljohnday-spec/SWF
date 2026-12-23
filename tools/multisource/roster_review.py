#!/usr/bin/env python3
"""Create a non-generative original-source 38-wrestler 41%-scaled review sheet."""
from pathlib import Path
from PIL import Image, ImageDraw
import io
import re
import sys
import zipfile

from bulk_stage import decode_sst, scale41

def make(parts, out):
    staged = []
    for part in parts:
        with zipfile.ZipFile(part) as z:
            for path in sorted(n for n in z.namelist() if n.endswith('/wrestler.zip')):
                actor = re.sub(r'^\d{2}_','',Path(path).parent.name)
                with zipfile.ZipFile(io.BytesIO(z.read(path))) as actor_zip:
                    all_ssts=[n for n in actor_zip.namelist() if n.lower().endswith('.sst')]
                    preferred=next((n for n in all_ssts if Path(n).name.lower()=='idle.sst'),None)
                    if not preferred:
                        raise ValueError(f"no original idle frame for {actor}")
                    original=decode_sst(actor_zip.read(preferred))
                    image=original.resize((scale41(original.width),scale41(original.height)),Image.Resampling.NEAREST)
                    staged.append((actor,image))
    if len(staged)!=38:
        raise ValueError(f"Expected exactly 38 owned 2012 source wrestler archives, found {len(staged)}")
    width=8*172; height=5*194
    sheet=Image.new('RGB',(width,height),(23,25,32))
    draw=ImageDraw.Draw(sheet)
    for i,(actor,image) in enumerate(staged):
        x=(i%8)*172; y=(i//8)*194
        # No positional modification to individual sprite except thumbnail placement.
        if image.width>160 or image.height>158:
            image.thumbnail((160,158),Image.Resampling.NEAREST)
        sheet.paste(image,(x+(172-image.width)//2,y+(164-image.height)//2),image)
        draw.text((x+5,y+166),actor[:24],fill='white')
    out.parent.mkdir(parents=True,exist_ok=True)
    sheet.save(out,'PNG')
    return staged

if __name__=='__main__':
    if len(sys.argv)!=7: raise SystemExit('usage: roster_review.py part01..part05 output.png')
    print('verified actors:',len(make([Path(v) for v in sys.argv[1:6]],Path(sys.argv[6]))))
