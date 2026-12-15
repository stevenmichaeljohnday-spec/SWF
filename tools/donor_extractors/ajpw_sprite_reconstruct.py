#!/usr/bin/env python3
"""Source-original SNES AJPW sprite recovery from OAM/VRAM/CGRAM.
Anonymous candidates only. OBJSEL parameters must come from game evidence.
"""
import argparse, hashlib, json
from pathlib import Path
from collections import defaultdict
from PIL import Image, ImageDraw

SIZES=((8,16),(8,32),(8,64),(16,32),(16,64),(32,64),(16,32),(16,32))
def sha(b):return hashlib.sha256(b).hexdigest()
# Exact SNES 5-bit -> 8-bit replication, cross-matched to real 1993 AJPW screenshots.
def expand5(value):return (value<<3)|(value>>2)
def load(folder,frame):
    data={}
    for key,length in (("oam",544),("vram",65536),("cgram",512)):
        b=(folder/f"{key}_{frame}.bin").read_bytes()
        if len(b)!=length:raise ValueError(f"{key}: expected {length} bytes, got {len(b)}")
        data[key]=b
    return data
def entries(oam,size_mode):
    if not 0<=size_mode<8:raise ValueError("size mode must be 0..7")
    for i in range(128):
        x,y,t,attr=oam[4*i:4*i+4]
        hi=(oam[512+i//4]>>(2*(i%4)))&3
        x+=256*(hi&1)
        if x>=256:x-=512
        if y>=224:y-=256
        size=SIZES[size_mode][1 if hi&2 else 0]
        if x+size<=0 or y+size<=0 or x>=256 or y>=224:continue
        yield {"index":i,"x":x,"y":y,"tile":t,"attr":attr,"size":size}
def render_obj(e,vram,cgram,base,name_select):
    size=e["size"]; attr=e["attr"]
    picture=Image.new("RGBA",(size,size),(0,0,0,0));out=picture.load()
    bank=(base+(name_select if attr&1 else 0))%65536
    pal=128+16*((attr>>1)&7)
    for ty in range(size//8):
        for tx in range(size//8):
            t=(e["tile"]+16*ty+tx)&255
            addr=(bank+t*32)%65536
            for row in range(8):
                bs=[vram[(addr+k)%65536] for k in (row*2,row*2+1,16+row*2,17+row*2)]
                for col in range(8):
                    bit=7-col
                    colour=sum(((bs[k]>>bit)&1)<<k for k in range(4))
                    if not colour:continue
                    p=2*(pal+colour); word=cgram[p]|(cgram[p+1]<<8)
                    rgba=(expand5(word&31),expand5((word>>5)&31),expand5((word>>10)&31),255)
                    x=8*tx+col;y=8*ty+row
                    if attr&0x40:x=size-1-x
                    if attr&0x80:y=size-1-y
                    out[x,y]=rgba
    return picture
def composite(data,base,size_mode,name_select,attribute=None):
    if base not in range(0,65536,8192):raise ValueError("base must be aligned to 8192")
    if name_select not in (4096,8192,12288,16384):raise ValueError("invalid name select")
    chosen=[e for e in entries(data["oam"],size_mode) if attribute is None or e["attr"]==attribute]
    canvas=Image.new("RGBA",(256,224),(0,0,0,0))
    for e in reversed(chosen):
        pic=render_obj(e,data["vram"],data["cgram"],base,name_select)
        x=e["x"];y=e["y"];l=max(0,x);t=max(0,y);r=min(256,x+pic.width);b=min(224,y+pic.height)
        if r>l and b>t:canvas.alpha_composite(pic.crop((l-x,t-y,r-x,b-y)),(l,t))
    return canvas,chosen
def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("memory_folder",type=Path);ap.add_argument("output_dir",type=Path)
    ap.add_argument("--frame",type=int,required=True)
    ap.add_argument("--obj-base",type=lambda s:int(s,0),required=True)
    ap.add_argument("--obj-size-mode",type=int,required=True)
    ap.add_argument("--name-select",type=int,choices=(4096,8192,12288,16384),required=True)
    args=ap.parse_args()
    data=load(args.memory_folder,args.frame)
    image,visible=composite(data,args.obj_base,args.obj_size_mode,args.name_select)
    if not visible:raise ValueError("no on-screen OAM entries")
    args.output_dir.mkdir(parents=True,exist_ok=True)
    image.save(args.output_dir/"full_plane_RGBA.png")
    candidate_records=[]
    for attr in sorted({e["attr"] for e in visible}):
        part,group=composite(data,args.obj_base,args.obj_size_mode,args.name_select,attr)
        bounds=part.getchannel("A").getbbox()
        if not bounds:continue
        filename=f"unknown_attr_{attr:02x}_original.png";pic=part.crop(bounds)
        pic.save(args.output_dir/filename)
        candidate_records.append({"file":filename,"oam_attr":f"0x{attr:02x}","indices":[e["index"] for e in group],"bounds":list(bounds),"native_size":list(pic.size),"sha256":sha((args.output_dir/filename).read_bytes()),"identity_verified":False})
    if candidate_records:
        sheet=Image.new("RGBA",(320,180*len(candidate_records)),"#333333");draw=ImageDraw.Draw(sheet)
        for i,r in enumerate(candidate_records):
            pic=Image.open(args.output_dir/r["file"])
            sheet.alpha_composite(pic,(10,i*180+25))
            draw.text((150,i*180+25),r["oam_attr"],fill="white")
            draw.text((150,i*180+45),"UNIDENTIFIED",fill="white")
        sheet.convert("RGB").save(args.output_dir/"candidate_contact_sheet.png")
    manifest={"frame":args.frame,"dump_sha256":{k:sha(v) for k,v in data.items()},"obj_base":hex(args.obj_base),"size_mode":args.obj_size_mode,"name_select":args.name_select,"objsel_register_independently_verified":False,"candidates":candidate_records,"warning":"OAM attributes are not wrestler identities. Verify actual OBJSEL and in-game names independently."}
    (args.output_dir/"manifest.json").write_text(json.dumps(manifest,indent=2)+"\n")
    print(json.dumps({"groups":len(candidate_records),"visible_oam":len(visible)}))
if __name__=="__main__":main()
