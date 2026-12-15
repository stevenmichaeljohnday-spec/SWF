#!/usr/bin/env python3
"""Clean-room SWFRM bank and 2x1 PNG: no donor data in GitHub Actions."""
import struct,subprocess,tempfile,zlib
from pathlib import Path
root=Path(__file__).resolve().parent
exe=root/'swfrm_probe'
def chunk(tag,payload):
    return struct.pack('>I',len(payload))+tag+payload+struct.pack('>I',zlib.crc32(tag+payload)&0xffffffff)
png=b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',2,1,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(b'\x00\xff\x00\x00\xff\x00\x00\xff\xff'))+chunk(b'IEND',b'')
with tempfile.TemporaryDirectory() as d:
    d=Path(d);(d/'pixel.png').write_bytes(png)
    hdr=struct.pack('<8sII',b'SWFRM01\0',1,1)
    rec=struct.pack('<HIHHHHHHhhHH',0,1,0,0,1,0,1,1,1,1,2,2)
    (d/'frames.bin').write_bytes(hdr+rec)
    subprocess.run([str(exe),str(d/'frames.bin'),'0','1','0',str(d/'pixel.png'),str(d/'frame.rgba'),'16'],check=True)
    expected=bytearray(16);expected[12:16]=b'\x00\x00\xff\xff'
    assert (d/'frame.rgba').read_bytes()==bytes(expected)
    for i,damage in enumerate((b'BADMAGIC'+hdr[8:]+rec,hdr+rec[:10],hdr+struct.pack('<HIHHHHHHhhHH',0,1,0,0,1,0,1,1,2,1,2,2))):
        p=d/f'bad{i}.bin';p.write_bytes(damage)
        r=subprocess.run([str(exe),str(p),'0','1','0',str(d/'pixel.png'),str(d/'unused'),'16'],capture_output=True)
        assert r.returncode!=0, f'fixture {i} accepted'
print('PASS donor-free sprite index, original RGBA composition, corrupted fixtures rejected')
