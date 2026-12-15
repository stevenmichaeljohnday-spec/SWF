#!/usr/bin/env python3
"""Audit complete CP498 static ROOM layer taxonomy against original data.win."""
import csv,hashlib,json,struct,sys
from collections import Counter
from pathlib import Path
root=Path(__file__).resolve().parent
b=Path(sys.argv[1]).read_bytes()
rows=list(csv.DictReader((root/'layers.csv').open(newline='')))
assets=list(csv.DictReader((root/'asset_placements.csv').open(newline='')))
background=list(csv.DictReader((root/'background_sprite_registry.csv').open(newline='')))
links=list(csv.DictReader((root/'instance_layers.csv').open(newline='')))
counts=Counter();empty_path=0;empty_tile=0
for r in rows:
 t=int(r['type']);counts[t]+=1
 off=int(r['offset']);n=int(r['record_bytes']);raw=b[off+48:off+n]
 assert raw.hex()==r['payload_hex']
 if t==0:assert n==48 and len(raw)==0;empty_path+=1
 elif t==4:
  assert n==60 and raw==bytes.fromhex('ffffffff0000000000000000');empty_tile+=1
 elif t==3:
  count=struct.unpack_from('<I',raw,16)[0]
  assert n-48==24+48*count
 elif t==2:
  count=struct.unpack_from('<I',raw)[0]
  assert n-48==4+4*count
 elif t==1:assert n==88
 else:raise AssertionError('unexpected layer type')
assert counts=={0:27,1:945,2:312,3:14,4:4},counts
assert len(rows)==1302 and len(background)==945 and len(assets)==107 and len(links)==1912
assert sum(int(x['sprite_id'])>=0 for x in background)==932
report={'source_sha256':hashlib.sha256(b).hexdigest(),'all_static_layers':1302,
'layer_types':dict(sorted(counts.items())),'fully_accounted':True,'instance_layer_memberships':len(links),
'background_sprite_links':932,'asset_placement_sprite_links':107,'asset_layers':14,
'path_layers_without_payload':empty_path,'tile_layers_with_empty_sentinels':empty_tile,
'limitations':'Static source room records verified; no claim of native scene-render equivalence, runtime-created elements or donor move mapping.'}
(root/'layer_coverage_certificate.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report,indent=2))
