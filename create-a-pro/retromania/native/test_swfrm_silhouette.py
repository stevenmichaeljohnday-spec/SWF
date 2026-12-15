#!/usr/bin/env python3
"""Source-neutral two-actor alpha overlap + gap + rejection fixtures."""
import json,struct,subprocess,tempfile,zlib,sys
from pathlib import Path
EXE=Path(sys.argv[1]).resolve()
def chunk(t,data):return struct.pack('>I',len(data))+t+data+struct.pack('>I',zlib.crc32(t+data)&0xffffffff)
# 4x4 opaque source sprite; no commercial art is distributed with CI.
png=b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',4,4,8,6,0,0,0))+chunk(b'IDAT',zlib.compress((b'\x00'+b'\x00\x00\xff\xff'*4)*4))+chunk(b'IEND',b'')
with tempfile.TemporaryDirectory() as temp:
 root=Path(temp);sheet=root/'fixture.png';sheet.write_bytes(png)
 rec=struct.Struct('<HIHHHHHHhhHH')
 frame=rec.pack(0,1,0,0,0,0,4,4,70,70,140,140)
 frame2=rec.pack(1,2,0,0,0,0,4,4,70,70,140,140)
 index=root/'frames.bin';index.write_bytes(struct.pack('<8sII',b'SWFRM01\0',2,2)+frame+frame2)
 def actor(a,s,x,y):return [str(a),str(s),'0',str(sheet),'50','30','50','100','50','100',str(x),str(y),'0']
 def run(aa,bb):return subprocess.run([str(EXE),str(index),*aa,*bb],capture_output=True,text=True)
 r=run(actor(0,1,150,180),actor(1,2,150,180));assert r.returncode==0,r.stderr
 j=json.loads(r.stdout);assert j['overlap_pixels']==16 and j['source_pixels_a']==16 and j['source_pixels_b']==16,j
 assert j['horizontal_bbox_gap']==0 and j['combat_verified'] is False
 r=run(actor(0,1,150,180),actor(1,2,162,180));assert r.returncode==0,r.stderr
 j=json.loads(r.stdout);assert j['overlap_pixels']==0 and j['horizontal_bbox_gap']==8,j
 r=run(actor(0,1,150,180),actor(0,1,150,180));assert r.returncode!=0
 r=run(actor(0,1,150,180),actor(1,2,-200,180));assert r.returncode!=0
 r=run(actor(0,1,150,180),actor(1,99,160,180));assert r.returncode!=0
print('CP485 PASS overlap/gap, invalid source, duplicate actor, out-of-frame')
