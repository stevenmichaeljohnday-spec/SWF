#!/usr/bin/env python3
"""Source sprite contact sheet read through exported C asset-bank API, not re-extracted YYTEX."""
import argparse,collections,ctypes,csv,hashlib,json
from pathlib import Path
from PIL import Image,ImageDraw
p=argparse.ArgumentParser();p.add_argument('--library',type=Path,required=True);p.add_argument('--bank',type=Path,required=True);p.add_argument('--manifest',type=Path,required=True);p.add_argument('--evidence',type=Path,required=True);p.add_argument('--out',type=Path,required=True);a=p.parse_args();a.out.parent.mkdir(parents=True,exist_ok=True)
lib=ctypes.CDLL(str(a.library));lib.swf505_asset_open.argtypes=[ctypes.c_char_p];lib.swf505_asset_open.restype=ctypes.c_void_p
lib.swf505_asset_frame.argtypes=[ctypes.c_void_p,ctypes.c_uint32,ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_ubyte),ctypes.c_uint32];lib.swf505_asset_frame.restype=ctypes.c_int
lib.swf505_asset_close.argtypes=[ctypes.c_void_p];lib.swf505_asset_close.restype=None
bank=lib.swf505_asset_open(str(a.bank).encode());assert bank
clips=json.loads(a.manifest.read_text())['clips']
original={(int(f['candidate_index']),0 if f['role_name_hint']=='in' else 1,int(f['ordinal'])):f for f in csv.DictReader(a.evidence.open(newline=''))}
groups=collections.defaultdict(list)
for r in clips:groups[r['actor_group']].append(r)
assert len(groups)==25
# A representative source-name pair per donor, without inferring move semantics.
sel=[]
for group,records in sorted(groups.items()):
 a0=[r for r in records if r['role_name_hint']=='in']
 a0.sort(key=lambda r:(-min(r['frame_count'],30),r['candidate_index']))
 sel.append((group,a0[0]['candidate_index'],a0[0]['move_name_hint']))
CW,CH=466,240;canvas=Image.new('RGB',(CW*5,CH*5),(245,245,242));draw=ImageDraw.Draw(canvas)
for ix,(group,cand,name) in enumerate(sel):
 x,y=ix%5*CW,ix//5*CH
 draw.rectangle((x,y,x+CW-3,y+CH-3),outline=(170,170,170),width=2)
 draw.text((x+12,y+8),group[:32],fill=(20,20,20))
 draw.text((x+12,y+27),name[:38],fill=(85,85,85))
 for role in (0,1):
  clip=clips[cand*2+role];n=clip['frame_count'];ids=[0,n//2,n-1]
  draw.text((x+6,y+68+role*83),'IN' if role==0 else 'PAIR?',fill=(90,90,90))
  for j,ordn in enumerate(ids):
   arr=(ctypes.c_ubyte*78400)()
   assert lib.swf505_asset_frame(bank,cand,role,ordn,arr,78400)==1
   rgba=bytes(arr);assert hashlib.sha256(rgba).hexdigest()==original[(cand,role,ordn)]['rgba_canvas_sha256']
   im=Image.frombytes('RGBA',(140,140),rgba)
   thumb=im.resize((77,77),resample=Image.Resampling.NEAREST)
   bg=Image.new('RGB',(77,77),(229,229,229));bg.paste(thumb,mask=thumb.getchannel('A'))
   xx=x+77+j*128;yy=y+49+role*83;canvas.paste(bg,(xx,yy))
   draw.text((xx+79,yy+31),str(ordn),fill=(105,105,105))
   im.close();thumb.close();bg.close()
 draw.text((x+10,y+220),'ORIGINAL SOURCE PIXELS — ROLE NOT VERIFIED',fill=(102,102,102))
lib.swf505_asset_close(bank)
canvas.save(a.out,optimize=True);canvas.close()
print('SWF505_NATIVE_BANK_CONTACT_PASS 25_actor_groups 150_accurate_native_frame_retrievals',a.out)
