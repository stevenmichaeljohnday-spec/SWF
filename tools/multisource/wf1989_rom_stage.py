#!/usr/bin/env python3
"""CP453: validate user-supplied original WWF Superstars ROM from recovered Basic Fun firmware.
Build the original 2-MiB graphics region in MAME's order, never rewriting ROM.
Decode raw 16x16 indexed tiles with tested Clang C and create diagnostic atlases.
These are uncomposed source tiles, not wrestler animations or approved Treatment D.
"""
from __future__ import annotations
import argparse,ctypes,hashlib,io,json,zipfile,zlib
from pathlib import Path
from PIL import Image,ImageDraw
# MAME technos/wwfsstar.cpp 1989 revision 7, sourced from GitHub.
# Expected CRC/SHA1 from public MAME wwfsstaru7 parent driver (NOT this firmware).
KNOWN_BASICFUN_ARCHIVE_SHA256="93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6"
CHIPS=[
 ('c951.114',0x80000,0xfa76d1f0,'f69f8e6d1c5f27b054133e0faa49a8e1a9c391b2'),
 ('24j4-0.115',0x40000,0xc4a589a3,'5511e77c8b381419d7c63971023783c26ef6d94b'),
 ('24j5-0.116',0x40000,0xd6bca436,'25857a840b93f7f106a3a5c7dde8e0a732f45013'),
 ('c950.117',0x80000,0xcca5703d,'d10ef7ef1789a4f1a732a7c08ab163ec0d347da1'),
 ('24j2-0.118',0x40000,0xdc1b7600,'bd80d7d4063f2b739ac9420132859c23473d9968'),
 ('24j3-0.119',0x40000,0x3ba12d43,'f60d5ff54fdef5a31fe1ee7041dda325ef6649c8'),
]

def sha(data):return hashlib.sha256(data).hexdigest()
def stage(archive,lib,destination):
 archive=Path(archive);lib=Path(lib);destination=Path(destination)
 if destination.exists():raise ValueError('output exists')
 if sha(archive.read_bytes())!=KNOWN_BASICFUN_ARCHIVE_SHA256:
  raise ValueError('not the SHA256-verified recovered Basic Fun wwfsstaru7 firmware archive')
 z=zipfile.ZipFile(archive)
 assert z.testzip() is None
 region=bytearray()
 audit=[]
 for name,size,crc,sha1_expected in CHIPS:
  info=z.getinfo(name)
  raw=z.read(name)
  if len(raw)!=size or (zlib.crc32(raw)&0xffffffff)!=info.CRC:
   raise ValueError(f'ROM chip provenance mismatch: {name}')
  region.extend(raw)
  audit.append({'chip':name,'bytes':len(raw),'crc32_firmware':f'{info.CRC:08x}','crc32_mame_reference':f'{crc:08x}',
   'mame_crc_match':info.CRC==crc,'sha1_firmware':hashlib.sha1(raw).hexdigest(),
   'mame_sha1_match':hashlib.sha1(raw).hexdigest()==sha1_expected,'sha256':sha(raw)})
 if len(region)!=0x200000:raise ValueError('incomplete sprite graphics region')
 native=ctypes.CDLL(str(lib.resolve()))
 native.wf1989_decode_tile.argtypes=[ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint8)]
 native.wf1989_decode_tile.restype=ctypes.c_int
 buf=(ctypes.c_uint8*len(region)).from_buffer(region)
 dest=destination;dest.mkdir(parents=True)
 tiles_per_page=2048
 palette=[(0,0,0)]+[(i*16,i*16,i*16) for i in range(1,16)]
 nonzero=0;tile_hashes=[]
 for page in range(16384//tiles_per_page):
  atlas=Image.new('P',(64*16,32*16),0)
  pal=[]
  for col in palette:pal.extend(col)
  atlas.putpalette(pal+[0]*(768-len(pal)))
  for local_id in range(tiles_per_page):
   tile_id=page*tiles_per_page+local_id
   arr=(ctypes.c_uint8*256)()
   if native.wf1989_decode_tile(buf,len(region),tile_id,arr)!=0:raise ValueError('native tile decode failed')
   pix=bytes(arr)
   if any(pix):nonzero+=1
   if page==0 and local_id<4:tile_hashes.append(sha(pix))
   tile=Image.frombytes('P',(16,16),pix)
   atlas.paste(tile,((local_id%64)*16,(local_id//64)*16))
  atlas.save(dest/f'raw_tiles_{page:02}.png')
 summary={'source':'Basic Fun WWE Ultra firmware /wwe17/games/wwfsstaru7.zip',
  'archive_sha256':sha(archive.read_bytes()),'sprite_region_sha256':sha(region),
  'source_mame_driver':'technos/wwfsstar.cpp','tile_layout':'16x16 4bpp plane split MAME layout',
  'chips':audit,'tile_count':16384,'nonempty_tile_count':nonzero,
  'graphics_banks_differ_from_public_MAME':all(a['mame_crc_match'] for a in audit)==False,
  'reference_rom_compatibility_certified':all(a['mame_crc_match'] for a in audit),
  'raw_tile_indexed_only':True,'character_pose_assembly_verified':False,
  'source_animation_timing_recovered':False,'native_gameplay_certified':False,
  'first_tile_sha256':tile_hashes}
 (dest/'source_tile_manifest.json').write_text(json.dumps(summary,indent=2))
 return summary
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('--archive',required=True);ap.add_argument('--native-lib',required=True);ap.add_argument('--out',required=True)
 a=ap.parse_args();print(json.dumps(stage(a.archive,a.native_lib,a.out),indent=2))
