#!/usr/bin/env python3
"""Unverified 20-wrestler first-pose diagnostic using 14-bit tile addresses.
Reuses actual original pixel indices and shared pose-zero coordinates, but the
columns, dimensions and RGB mapping are *hypotheses*. Not import-ready artwork.
Usage: python rage_pose14_diagnostic.py --tab-dir original --chr-dir original --out diagnostic.png
Dependencies: Pillow; bundled decode_chr.py from local research tools or adapt load_tiles.
"""
from pathlib import Path
import argparse
from PIL import Image, ImageDraw

PALETTE=[(0,0,0,0),(240,240,240,255),(234,178,110,255),(236,101,93,255),
(62,165,241,255),(255,220,100,255),(151,89,218,255),(64,173,121,255),
(238,126,212,255),(181,180,174,255),(43,89,173,255),(149,75,61,255),
(242,237,173,255),(94,65,111,255),(30,30,37,255),(250,250,250,255)]
LAYOUT={16:(6,4),17:(5,6),8:(5,1)}  # DIAGNOSTIC, not recovered dimensions.
def be16(b,i):return int.from_bytes(b[i:i+2],"big")
def decode_chr(b):
    counts=[int.from_bytes(b[i:i+4],"big") for i in range(0,0x70,4)]
    offsets=[int.from_bytes(b[i:i+4],"big") for i in range(0x80,0xf0,4)]
    tiles=[]
    for g in range(27):
        for j in range(counts[g+1]-counts[g]):
            r=b[offsets[g]+j*(g+5):offsets[g]+(j+1)*(g+5)]
            mask=int.from_bytes(r[:4],"big")
            assert mask.bit_count()==g
            override=iter(r[5:]);pix=[]
            for k in range(32):
                v=next(override) if (mask&(1<<(31-k))) else r[4]
                pix.extend((v>>4,v&15))
            tiles.append(pix)
    assert len(tiles)==counts[27]
    assert (len(b)-offsets[27])%32==0
    for at in range(offsets[27],len(b),32):
        tiles.append([v for byte in b[at:at+32] for v in (byte>>4,byte&15)])
    return tiles

def render(tab,tiles):
    z=[be16(tab,k) for k in range(0,10,2)]
    pose,streams,index=(tab[a:b] for a,b in zip(z,z[1:4]))
    start,end=be16(pose,0),be16(pose,2)
    offsets=[be16(index,k) for k in range(0,len(index),2)]
    canvas=Image.new("RGBA",(120,124))
    for at in range(start,end-2,4):
        si=be16(pose,at)//2
        x=int.from_bytes(pose[at+2:at+3],"big",signed=True)
        y=int.from_bytes(pose[at+3:at+4],"big",signed=True)
        if si not in LAYOUT:continue
        cols,rows=LAYOUT[si]
        pos=offsets[si];i=0
        while pos+2<=len(streams):
            w=be16(streams,pos);pos+=2
            if w==0x8000:break
            tile=w&0x3fff
            col,row=divmod(i,rows);i+=1
            if tile>=len(tiles) or col>=cols:continue
            im=Image.new("RGBA",(8,8))
            im.putdata([PALETTE[v] for v in tiles[tile]])
            px=60+x+col*8;py=110+y+row*8
            if 0<=px<=112 and 0<=py<=116:canvas.alpha_composite(im,(px,py))
    return canvas

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--tab-dir",required=True,type=Path)
    p.add_argument("--chr-dir",required=True,type=Path)
    p.add_argument("--out",required=True,type=Path)
    a=p.parse_args()
    names=sorted(p.stem for p in a.tab_dir.glob("*.TAB") if p.stem!="REF")
    sheet=Image.new("RGB",(1300,1240),"#151c24");draw=ImageDraw.Draw(sheet)
    for i,name in enumerate(names):
        im=render((a.tab_dir/(name+".TAB")).read_bytes(),
                  decode_chr((a.chr_dir/(name+".CHR")).read_bytes()))
        bounds=im.getbbox()
        if bounds:
            cropped=im.crop(bounds)
            scale=cropped.resize((cropped.width*3,cropped.height*3),Image.Resampling.NEAREST)
            x=(i%5)*260+(260-scale.width)//2;y=(i//5)*310+33
            if x>=0 and y>=0 and x+scale.width<=sheet.width and y+scale.height<=sheet.height:
                sheet.paste(scale,(x,y),scale)
        draw.text(((i%5)*260+7,(i//5)*310+8),name+" | UNVERIFIED",fill="white")
    sheet.save(a.out)
    print("Created",len(names),"UNVERIFIED first-pose geometry tests:",a.out)
if __name__=="__main__":main()
