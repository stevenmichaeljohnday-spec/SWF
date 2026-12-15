#!/usr/bin/env python3
"""Donor-free compile fixture for native paired-source frame and atomics."""
import struct,zlib,subprocess,tempfile,sys
from pathlib import Path
BIN=Path(sys.argv[1]).resolve()
def chunk(t,b):return struct.pack('>I',len(b))+t+b+struct.pack('>I',zlib.crc32(t+b)&0xffffffff)
raw=(b'\x00'+b'\xee\x33\x55\xff'*4)*4
png=b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',4,4,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(raw))+chunk(b'IEND',b'')
with tempfile.TemporaryDirectory() as td:
 p=Path(td);(p/'synthetic.png').write_bytes(png)
 rec=struct.Struct('<HIHHHHHHhhHH')
 bank=struct.pack('<8sII',b'SWFRM01\0',2,2)
 bank+=rec.pack(0,11,0,0,0,0,4,4,65,70,140,140)
 bank+=rec.pack(1,22,0,0,0,0,4,4,65,70,140,140)
 (p/'synthetic_index.bin').write_bytes(bank)
 r=subprocess.run([str(BIN),str(p/'synthetic_index.bin'),str(p/'synthetic.png')],text=True,capture_output=True)
 assert r.returncode==0,(r.stdout,r.stderr)
 print(r.stdout.strip())
