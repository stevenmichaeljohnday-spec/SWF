#!/usr/bin/env python3
"""Read-only original-source/cross-bundle evidence checks for CP442 private assets."""
import argparse
import hashlib
import io
import json
from pathlib import Path
import zipfile
from PIL import Image
from bulk_stage import decode_sst, scale41

def sha(b):return hashlib.sha256(b).hexdigest()

def verify(parts,frame_index,bundle):
    records=json.loads(frame_index.read_text())
    keyed={(r['actor'],r['asset']):r for r in records}
    if len(keyed)!=len(records):raise ValueError('duplicate actor / original SST name')
    checks=0
    with zipfile.ZipFile(bundle) as stage:
        names=set(stage.namelist())
        if len(names)!=len(records):raise ValueError('bundle file count mismatch')
        if stage.testzip():raise ValueError('bundle CRC failed')
        if any(r['private_frame_path'] not in names for r in records):
            raise ValueError('missing one or more source sprite PNGs')
        for part in parts:
            with zipfile.ZipFile(part) as parent:
                for name in parent.namelist():
                    if not name.endswith('/wrestler.zip'):continue
                    dirname=Path(name).parent.name
                    actor=dirname.split('_',1)[1]
                    with zipfile.ZipFile(io.BytesIO(parent.read(name))) as child:
                        idle=next((n for n in child.namelist() if Path(n).name.lower()=='idle.sst'),None)
                        if not idle:raise ValueError('missing original actor idle source')
                        row=keyed[(actor,idle)]
                        payload=child.read(idle)
                        if sha(payload)!=row['asset_sha256']:
                            raise ValueError('original source hash mismatch for '+actor)
                        original=decode_sst(payload)
                        w,h=original.size
                        expected=original.resize((scale41(w),scale41(h)),Image.Resampling.NEAREST)
                        actual=Image.open(io.BytesIO(stage.read(row['private_frame_path']))).convert('RGBA')
                        if expected.tobytes()!=actual.tobytes():
                            raise ValueError('pixel mismatch for '+actor)
                        checks+=1
    if checks!=38:raise ValueError('expected 38 actor-by-actor pixel proofs')
    return {"schema":"swf.cp442.full-original-source-check.v1",
            "source_original_actor_idle_pixel_proofs":checks,
            "indexed_source_frames":len(records),"bundled_source_frames":len(names),
            "full_zip_crc":"PASS", "asset_bundle_sha256":sha(bundle.read_bytes()),
            "full_sprite_timing_verified":False,"full_native_gameplay_verified":False}

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--part',type=Path,action='append',required=True)
    p.add_argument('--index',type=Path,required=True);p.add_argument('--bundle',type=Path,required=True)
    p.add_argument('--out',type=Path,required=True);a=p.parse_args()
    result=verify(a.part,a.index,a.bundle)
    a.out.write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result,indent=2))
