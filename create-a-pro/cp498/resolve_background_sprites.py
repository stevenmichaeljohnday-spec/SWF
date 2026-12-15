#!/usr/bin/env python3
"""Resolve CP498 room background-layer sprite indices directly to SPRT names.
No donor source modifications and no inferred runtime positioning.
"""
import csv, hashlib, json, struct, sys
from pathlib import Path
root=Path(__file__).resolve().parent
b=Path(sys.argv[1]).read_bytes()
u=lambda p:struct.unpack_from('<I',b,p)[0]
i=lambda p:struct.unpack_from('<i',b,p)[0]
assert b[:4]==b'FORM' and u(4)+8==len(b)
chunks={}; p=8
while p<len(b):
 n=u(p+4); assert p+8+n<=len(b);chunks[b[p:p+4]]=(p+8,p+8+n);p+=8+n
assert p==len(b)
ss,se=chunks[b'STRG'];a,z=chunks[b'SPRT'];sprite_count=u(a)
assert a+4+sprite_count*4<=z

def name(ptr):
 assert ss<=ptr<se
 return b[ptr:b.index(b'\0',ptr,se)].decode('utf-8')
def sprite_name(idx):
 assert 0<=idx<sprite_count
 p=u(a+4+idx*4);assert a+4+sprite_count*4<=p<z
 return name(u(p))
rows=list(csv.DictReader((root/'layers.csv').open(newline='')))
back=list(csv.DictReader((root/'background_layer_fields.csv').open(newline='')))
assert len(back)==945
resolved=[];irow=0
for layer in rows:
 if int(layer['type'])!=1:continue
 row=back[irow];irow+=1
 off=int(layer['offset']);idx=i(off+48+8)
 assert idx==int(row['asset_index_candidate']) and int(row['source_offset'])==off
 assert row['room']==layer['room'] and row['layer']==layer['name']
 assert idx==-1 or 0<=idx<sprite_count
 sn=sprite_name(idx) if idx>=0 else ''
 if sn: assert sn.startswith('spr_')
 resolved.append(dict(room_id=layer['room_id'],room=layer['room'],layer_id=layer['layer_id'],layer=layer['name'],
                      layer_depth=layer['depth'],layer_offset_x=layer['x_offset'],layer_offset_y=layer['y_offset'],
                      source_offset=off,sprite_id=idx,sprite=sn))
assert irow==945 and len(resolved)==945
with (root/'background_sprite_registry.csv').open('w',newline='') as f:
 w=csv.DictWriter(f,fieldnames=list(resolved[0]));w.writeheader();w.writerows(resolved)
report=dict(source_sha256=hashlib.sha256(b).hexdigest(),layers=len(resolved),
 mapped=sum(int(r['sprite_id'])>=0 for r in resolved),empty=sum(int(r['sprite_id'])<0 for r in resolved),
 distinct_sprite_ids=len({int(r['sprite_id']) for r in resolved if int(r['sprite_id'])>=0}),
 sprite_table_count=sprite_count,all_nonnegative_indices_resolved=True,
 note='SPRT index-to-name mapping verified; frame artwork and native composition not verified.')
(root/'background_sprite_verification.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report,indent=2))
