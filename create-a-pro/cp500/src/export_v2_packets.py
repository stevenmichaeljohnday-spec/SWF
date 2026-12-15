#!/usr/bin/env python3
"""Upgrade CP499 original source pixels to a draw-order-preserving CP500 packet.
No image regeneration, no donor engine cloning, no inferred runtime flags.
"""
from pathlib import Path
import hashlib,json,struct,sys
ROOT=Path(__file__).resolve().parents[2]
P499=ROOT/'CP499/native/scenes'
OUT=ROOT/'CP500/scenes';OUT.mkdir(parents=True,exist_ok=True)
summary=[]
for path in sorted(P499.glob('*.swf499')):
    room=path.stem
    manifest=json.loads((P499/f'{room}.json').read_text())
    records=manifest['source_records']
    raw=path.read_bytes()
    magic,w,h,n=struct.unpack_from('<8sIII',raw)
    assert magic==b'SWF499P1' and n==len(records) and w==1680 and h==720
    dest=bytearray(struct.pack('<8sIII',b'SWF500P1',w,h,n));off=20;layers=[];old_depth=2**31-1
    for j,rec in enumerate(records):
        x,y,sw,sh,size=struct.unpack_from('<iiIII',raw,off);off+=20
        pix=raw[off:off+size];off+=size
        assert len(pix)==size==sw*sh*4 and (x,y)==tuple(rec['position'])
        assert hashlib.sha256(pix).hexdigest()==rec['rgba_sha256']
        depth=int(rec['depth']);assert depth<=old_depth;old_depth=depth
        dest+=struct.pack('<iiiIIII',depth,x,y,sw,sh,size,1)
        dest+=pix
        layers.append({'sprite_id':rec['sprite_id'],'layer':rec['layer'],'depth':depth,'mode':rec['mode'],'source_sprite':rec['source_sprite'],'source_sha256':rec['rgba_sha256']})
    assert off==len(raw)
    output=OUT/f'{room}.swf500';output.write_bytes(dest)
    (OUT/f'{room}.json').write_text(json.dumps({'room':room,'records':n,'width':w,'height':h,'layers':layers,'source_cp499_sha256':hashlib.sha256(raw).hexdigest(),'packet_sha256':hashlib.sha256(dest).hexdigest(),'runtime_visibility':'provisional all visible','unresolved':manifest['unresolved']},indent=2)+'\n')
    summary.append({'room':room,'records':n,'bytes':len(dest),'packet_sha256':hashlib.sha256(dest).hexdigest(),'unresolved':manifest['unresolved']})
(OUT/'registry.json').write_text(json.dumps({'rooms':summary,'note':'source RGBA preserved byte-for-byte; actual donor gameplay visibility not yet certified'},indent=2)+'\n')
print('SWF_CP500_PACKET_PRESERVATION_PASS',len(summary),'rooms',sum(x['records'] for x in summary),'unchanged source sprites')
