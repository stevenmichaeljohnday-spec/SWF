#!/usr/bin/env python3
"""WrestleFest 15-opaque-colour EXPERIMENT. NOT approved artwork.
Deterministic no-dither mapping; preserves geometry, opacity and original input.
"""
import argparse
from pathlib import Path
from PIL import Image
P=[(0,0,0),(102,34,17),(153,68,34),(187,85,51),(238,119,68),
   (255,170,136),(255,238,204),(68,34,17),(136,68,34),(238,238,238),
   (153,153,153),(0,34,102),(34,85,187),(153,0,25),(238,60,67)]
def nearest(rgb,candidates):
    def conv(c):
        v=c/255.0
        return v/12.92 if v<=0.04045 else ((v+0.055)/1.055)**2.4
    v=tuple(conv(c) for c in rgb)
    return min(candidates,key=lambda q:sum(w*(x-conv(y))**2 for x,y,w in zip(v,q,(0.26,0.65,0.09))))
def convert(im):
    out=Image.new('RGBA',im.size,(0,0,0,0))
    for y in range(im.height):
        for x in range(im.width):
            r,g,b,a=im.getpixel((x,y))
            if a<128:continue
            m=max(r,g,b)
            if b>r*1.15 and b>g*1.10 and y>=38: q=[P[i] for i in (0,10,11,9)]
            elif r>g*1.65 and r>b*1.45 and g<100 and y>=35: q=[P[i] for i in (0,13,14)]
            elif m-min(r,g,b)<24 and m>110: q=[P[i] for i in (0,9,10)]
            elif y<32 and r<130 and g<100 and b<95:q=[P[i] for i in (0,1,7,8)]
            else:q=P
            out.putpixel((x,y),(*nearest((r,g,b),q),255))
    return out
if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('approved_source');ap.add_argument('candidate_output');a=ap.parse_args()
    src=Image.open(a.approved_source).convert('RGBA');assert src.size==(52,94)
    dest=Path(a.candidate_output);assert dest.resolve()!=Path(a.approved_source).resolve()
    converted=convert(src);converted.save(dest,optimize=True)
    print('CANDIDATE_ONLY, colours:',len({p[:3] for p in converted.getdata() if p[3]>127}))
