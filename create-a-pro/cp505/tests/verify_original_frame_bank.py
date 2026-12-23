#!/usr/bin/env python3
"""Independent full-bank decoder, referencing CP503's SHA256 of each original YYTEX canvas."""
import argparse,csv,hashlib,json,struct,zlib,collections
from pathlib import Path
ap=argparse.ArgumentParser();ap.add_argument('bank',type=Path);ap.add_argument('evidence',type=Path);ap.add_argument('manifest',type=Path);a=ap.parse_args()
b=a.bank.read_bytes();h=struct.unpack_from('<8s7I',b,0)
assert h[:4]==(b'SWF505B1',1,140,140),h
_,version,w,ht,nclips,nrefs,nimages,flags=h
assert flags==0 and nclips==1692 and nrefs==11541
p=36
clips=[struct.unpack_from('<5I',b,p+i*20) for i in range(nclips)];p+=20*nclips
refs=struct.unpack_from(f'<{nrefs}I',b,p);p+=4*nrefs
entries=[struct.unpack_from('<QIII32s',b,p+i*52) for i in range(nimages)];p+=52*nimages
assert entries[0][0]==p
pixels=[]
for off,length,crc,rawlen,sha in entries:
 assert rawlen==140*140*4 and off+length<=len(b)
 raw=zlib.decompress(b[off:off+length]);assert len(raw)==rawlen and zlib.crc32(raw)==crc
 assert hashlib.sha256(raw).digest()==sha
 pixels.append(raw)
rows=list(csv.DictReader(a.evidence.open(newline='')))
assert len(rows)==nrefs
source={(int(r['candidate_index']),0 if r['role_name_hint']=='in' else 1,int(r['ordinal'])):r for r in rows}
assert len(source)==nrefs
manifest=json.loads(a.manifest.read_text())['clips'];assert len(manifest)==nclips
frame_count=0;actors=set();same_reference_count=0
for ix,(candidate,role,sprite,first,count) in enumerate(clips):
 meta=manifest[ix]
 assert candidate==ix//2 and role==ix%2 and first==frame_count
 assert meta['candidate_index']==candidate and meta['frame_count']==count and meta['source_sprite_id']==sprite
 assert meta['duration'] is None and not meta['timing_authenticated'] and not meta['role_authenticated']
 actors.add(meta['actor_group'])
 for ordinal in range(count):
  rec=source[(candidate,role,ordinal)];assert int(rec['sprite_id'])==sprite
  id_=refs[first+ordinal];assert id_<nimages
  assert entries[id_][4].hex()==rec['rgba_canvas_sha256']
  frame_count+=1
assert frame_count==nrefs and len(actors)==25
print('SWF505_SOURCE_FRAME_SHA256_PASS frame_refs=',nrefs,'unique_frames=',nimages,'source_name_clips=',nclips,'actor_groups=',len(actors))
