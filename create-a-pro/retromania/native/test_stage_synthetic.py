#!/usr/bin/env python3
"""Donor-free 140x140 stage fixture. Uses synthetic 2x2 RGBA source pixels."""
from pathlib import Path
from tempfile import TemporaryDirectory
import struct,zlib,subprocess,sys
exe=Path(sys.argv[1])
def chunk(t,b):return struct.pack('>I',len(b))+t+b+struct.pack('>I',zlib.crc32(t+b)&0xffffffff)
def make_png():
 rgba=[(255,0,0,255)]*2+[(0,0,255,255)]*2
 raw=b''.join(b'\x00'+bytes(c for px in rgba for c in px) for _ in range(2))
 return b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',4,2,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(raw))+chunk(b'IEND',b'')
with TemporaryDirectory() as d:
 d=Path(d);png=d/'original.png';png.write_bytes(make_png())
 idx=d/'frames.bin';out=d/'render.rgba'
 rec=struct.Struct('<HIHHHHHHhhHH')
 idx.write_bytes(struct.pack('<8sII',b'SWFRM01\0',2,2)+rec.pack(0,2,0,0,0,0,2,2,65,40,140,140)+rec.pack(1,3,0,0,2,0,2,2,65,40,140,140))
 def actor(a,s,x,z):return [str(a),str(s),'0',str(png),'60','30','20','100','20','100',str(x),'170',str(z)]
 cmd=[str(exe),str(idx),str(out),'2',*actor(0,2,160,0),*actor(1,3,160,1)]
 proc=subprocess.run(cmd,capture_output=True,text=True)
 assert proc.returncode==0,proc.stderr
 pixels=out.read_bytes();assert len(pixels)==320*240*4
 def pixel(x,y):return tuple(pixels[(y*320+x)*4:(y*320+x)*4+4])
 assert pixel(155,81)==(0,0,255,255),pixel(155,81)
 assert pixel(160,170)!=(0,0,255,255)
 cmd=[str(exe),str(idx),str(out),'2',*actor(0,2,160,2),*actor(1,3,160,0)]
 proc=subprocess.run(cmd,capture_output=True,text=True)
 assert proc.returncode==0,proc.stderr
 pixels=out.read_bytes();assert pixel(155,81)==(255,0,0,255),pixel(155,81)
 cmd=[str(exe),str(idx),str(out),'2',*actor(0,2,160,0),*actor(2,3,160,1)]
 proc=subprocess.run(cmd,capture_output=True,text=True)
 assert proc.returncode!=0
print('CP484 PASS clean room native 320x240 alpha z-depth stable, invalid actor fail-closed')
