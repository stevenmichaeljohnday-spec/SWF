"""Create only copyright-free deterministic PNG fixture for real compositor CI."""
import struct,zlib,sys
from pathlib import Path
p=Path(sys.argv[1]);p.mkdir(parents=True,exist_ok=True)
width=height=10
raw=b''.join(b'\x00'+bytes(v for x in range(width) for v in (255 if x==row else 35, 65, 175, 255)) for row in range(height))
def chunk(kind,payload):return struct.pack('>I',len(payload))+kind+payload+struct.pack('>I',zlib.crc32(kind+payload)&0xffffffff)
png=b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',width,height,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(raw))+chunk(b'IEND',b'')
(p/'0123456789abcdef.png').write_bytes(png)
print('CP467 fixture',len(png))
