#!/usr/bin/env python3
"""Export exploratory pose-zero DIAGNOSTICS only; do not promote as original game sprites.
Usage: python rage_pose_probe.py --tab-dir original --decoded-dir decoded --out diagnostics
Requires Pillow. Data graphics are real but palette and placement semantics are UNVERIFIED.
"""
import argparse
import json
from pathlib import Path
from PIL import Image, ImageDraw
PAL=[(0,0,0,0),(240,240,240,255),(234,178,110,255),(236,101,93,255),
(62,165,241,255),(255,220,100,255),(151,89,218,255),(64,173,121,255),
(238,126,212,255),(181,180,174,255),(43,89,173,255),(149,75,61,255),
(242,237,173,255),(94,65,111,255),(30,30,37,255),(250,250,250,255)]
def u16(b,p): return int.from_bytes(b[p:p+2],"big")
def tile_image(b,i):
    pix=[v for byte in b[i*32:i*32+32] for v in (byte>>4,byte&15)]
    if len(pix)!=64:raise ValueError("Tile index outside decoded graphics")
    im=Image.new("RGBA",(8,8))
    im.putdata([PAL[v] for v in pix])
    return im
def pose0(tab,decoded):
    bounds=[u16(tab,p) for p in range(0,10,2)]
    if bounds[0]!=10 or bounds[4]!=len(tab):raise ValueError("Invalid TAB")
    ps,stream,directory=[tab[a:b] for a,b in zip(bounds,bounds[1:4])]
    frame=ps[u16(ps,0):u16(ps,2)]
    if not frame.endswith(b"\xff\xff"):raise ValueError("Missing frame terminator")
    refs=[]
    cur=0
    while cur<len(frame)-2:
        ref=u16(frame,cur)
        if ref==0x8000:
            cur+=2
            continue
        if ref&1:raise ValueError("Unaligned stream reference")
        refs.append((ref//2,int.from_bytes(frame[cur+2:cur+3],"big",signed=True),
                     int.from_bytes(frame[cur+3:cur+4],"big",signed=True)))
        cur+=4
    offsets=[u16(directory,k) for k in range(0,len(directory),2)]
    im=Image.new("RGBA",(248,216))
    count=0
    for s,px,py in refs:
        pos=offsets[s]
        x=y=0
        while pos+2<=len(stream):
            w=u16(stream,pos)
            pos+=2
            if w==0x8000:break
            if w&0x8000:
                x=(w>>8)&127;y=w&255
                continue
            t=w&0x1fff
            if t>=len(decoded)//32:continue
            dx,dy=px+x+100,py+y+110
            if 0<=dx<=240 and 0<=dy<=208:
                im.alpha_composite(tile_image(decoded,t),(dx,dy))
                count+=1
            x+=8
        else:raise ValueError("Unterminated stream")
    return im,{"stream_count":len(refs),"drawn_tiles":count}
def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--tab-dir",type=Path,required=True)
    p.add_argument("--decoded-dir",type=Path,required=True)
    p.add_argument("--out",type=Path,required=True)
    a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True)
    names=[p.stem for p in sorted(a.tab_dir.glob("*.TAB"))]
    sheet=Image.new("RGB",(5*320,((len(names)+4)//5)*300),"#171d29")
    draw=ImageDraw.Draw(sheet)
    stats={}
    for n,name in enumerate(names):
        im,stats[name]=pose0((a.tab_dir/(name+".TAB")).read_bytes(),
                              (a.decoded_dir/(name+".4bpp")).read_bytes())
        im.save(a.out/(name+"_pose0_DIAGNOSTIC.png"))
        bb=im.getbbox()
        if bb:
            cropped=im.crop(bb)
            zoom=cropped.resize((cropped.width*2,cropped.height*2),Image.Resampling.NEAREST)
            x=(n%5)*320+(320-zoom.width)//2
            y=(n//5)*300+35
            if x>=0 and y>=0 and x+zoom.width<=sheet.width and y+zoom.height<=sheet.height:
                sheet.paste(zoom,(x,y),zoom)
        draw.text(((n%5)*320+8,(n//5)*300+8),name+" | NOT VERIFIED",fill="white")
    sheet.save(a.out/"Rage_21_pose0_DIAGNOSTIC.png")
    (a.out/"diagnostic.json").write_text(json.dumps({
      "verification":"NOT_A_VERIFIED_POSE","palette":"SYNTHETIC_DEBUG_COLOURS",
      "hypotheses":["Negative stream words treated as cursor positions",
                    "All positive tile words masked to 13 bits",
                    "Horizontal tile stepping by 8 pixels"],
      "characters":stats},indent=2)+"\n")
    print("Generated",len(names),"character geometry probes; these are NOT assembled source sprites")
if __name__=="__main__":main()
