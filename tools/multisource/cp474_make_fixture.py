#!/usr/bin/env python3
"""Deterministic original synthetic PNGs, never donor game content."""
from pathlib import Path
import struct, sys, zlib,hashlib
root=Path(sys.argv[1]);root.mkdir(parents=True,exist_ok=True)
def chunk(kind,payload):
    return struct.pack('>I',len(payload))+kind+payload+struct.pack('>I',zlib.crc32(kind+payload)&0xffffffff)
for key,color in [('0123456789abcdef',(50,100,150,255)),('fedcba9876543210',(180,40,80,255))]:
    width=height=10
    rgba=bytes(color)
    raw=b''.join(b'\x00'+rgba*width for _ in range(height))
    png=b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',width,height,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(raw))+chunk(b'IEND',b'')
    (root/(key+'.png')).write_bytes(png)
    print(key,hashlib.sha256(png).hexdigest())
# Construct a strictly valid tiny SWF43ANI version 2 fixture. This is original
# synthetic binary metadata, not an extracted commercial animation bank.
def clip(i):
    name=('fixture_clip_%d'%i).encode().ljust(64,b'\x00')
    ids=struct.pack('<24h',*([0]*24))
    record=struct.pack('<I',i)+name+struct.pack('<I',3)+ids
    record+=struct.pack('<i4f2H',1-i,0.,0.,0.,0.,0,0)
    assert len(record)==144
    return record
def actor(i,key):
    name=('fixture_actor_%d'%i).encode().ljust(64,b'\x00')
    sprite=key.encode()+struct.pack('<ffHHI',0.,0.,10,10,0)
    assert len(sprite)==32
    return name+sprite
bank=b'SWF43ANI'+struct.pack('<4I',2,2,2,1)+clip(0)+clip(1)+actor(0,'0123456789abcdef')+actor(1,'fedcba9876543210')
assert len(bank)==24+2*144+2*(64+32)
(root/'fixture_bank.swf43ani').write_bytes(bank)
print('sourcebank',hashlib.sha256(bank).hexdigest())
with (root/'fixture_manifest.tsv').open('w') as f:
    for key in ('0123456789abcdef','fedcba9876543210'):
        f.write(f"{key} 10 10 {hashlib.sha256((root/(key+'.png')).read_bytes()).hexdigest()}\n")
