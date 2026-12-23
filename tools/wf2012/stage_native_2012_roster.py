#!/usr/bin/env python3
"""CP413: Stage authentic 41%-scale 2012 sprite banks for existing 1991 art-ingest.

This does NOT assert that source 2012 animations have compatible 1991 timing,
contact or moves. Missing/clipped sprite positions are rejected for that pose,
not filled with an unrelated sprite. Original source textures never modified.
No commercial source pixels go into the public repository.
"""
from __future__ import annotations
import argparse, csv, hashlib, json, re
from pathlib import Path
from PIL import Image

CANVAS = (256, 320)
PRIMARY_SLOT = 44
MAX_NATIVE_SLOT = 75
LOW_SPARE_SLOTS = tuple(range(33, 39))  # verified unused in CP409 baseline; class templates 39..43 protected

def character_sort_key(name):
    return (0 if name == '00_Randy Savage' else 1, name.lower())

def clean_slug(name):
    return re.sub(r'[^a-z0-9]+', '_', name.lower()).strip('_')

def stage(bank_root: Path, mapping_path: Path, dest: Path, approved_csv: Path, only=None):
    native = json.loads(mapping_path.read_text())
    # CP410 historical pose map: native pose -> donor sprite-position ID.
    if len(native) < 80 or len(set(native.values())) < 80:
        raise ValueError('historical pose mapping missing or not sufficiently varied')
    pass_ids = set()
    with approved_csv.open(newline='') as f:
        for row in csv.DictReader(f):
            if int(row['first_pass']) and int(row['pack_imported']):
                pass_ids.add(int(row['native_pose']))
    if not pass_ids:
        raise ValueError('no tested CP410 first-pass native poses')
    folders = sorted((p for p in bank_root.iterdir() if p.is_dir() and (p/'source_poses.json').exists()),key=lambda p: character_sort_key(p.name))
    if len(folders)!=38:
        raise ValueError(f'expected 38 independently imported source banks; found {len(folders)}')
    dest.mkdir(parents=True,exist_ok=True)
    report = []
    for i,folder in enumerate(folders):
        actor = folder.name
        slot = PRIMARY_SLOT + i if i < 32 else LOW_SPARE_SLOTS[i-32]
        source_poses=json.loads((folder/'source_poses.json').read_text())
        out=dest/clean_slug(actor)/'out'
        if only is None or actor in only:
            out.mkdir(exist_ok=True,parents=True)
        rendered=0;clipped=0;missing=0
        texture_cache={}
        rows=[]
        for pose in sorted(pass_ids):
            source_id=str(native[str(pose)])
            entry=source_poses.get(source_id)
            if not entry:
                missing+=1;rows.append({'pose':pose,'source_id':source_id,'status':'missing_source_position'});continue
            if entry['clip_if_256x320_canvas']:
                clipped+=1;rows.append({'pose':pose,'source_id':source_id,'status':'clipped_canvas'});continue
            if only is not None and actor not in only:
                rendered+=1;continue
            tex_id=int(entry['texture_id'])
            if tex_id not in texture_cache:
                path=folder/'textures'/f'{tex_id:04d}.png'
                if not path.exists():
                    raise FileNotFoundError(f'{actor}: position {source_id} references missing texture {path}')
                with Image.open(path) as img:
                    texture_cache[tex_id]=img.convert('RGBA')
            src=texture_cache[tex_id]
            cv=Image.new('RGBA',CANVAS)
            cv.alpha_composite(src,(int(entry['x']),int(entry['y'])))
            cv.save(out/f'pose_{pose:04d}.png',compress_level=1)
            rendered+=1
            rows.append({'pose':pose,'source_id':source_id,'status':'staged','texture_id':tex_id})
        staged=(only is None or actor in only)
        if staged:
            (dest/clean_slug(actor)/'source_to_native_manifest.json').write_text(json.dumps(rows,indent=2)+'\n')
        report.append({'source_character':actor,'stable_key':clean_slug(actor),'proposed_slot':slot,
                       'within_cp409_capacity':0<=slot<=MAX_NATIVE_SLOT,'approved_pose_set':len(pass_ids),
                       'staged':staged,'art_pose_count':rendered,'missing_source':missing,
                       'clipped_rejected':clipped,'texture_bank':str(folder),
                       'status':'rendered_not_gameplay_verified' if staged else 'preflight_only'})
        print(f'{actor:27s} slot={slot:2d} pose={rendered:2d}/{len(pass_ids)} clipped={clipped} missing={missing} staged={staged}',flush=True)
    assert len({a['stable_key'] for a in report})==38
    assert len({a['proposed_slot'] for a in report})==38
    summary={'source':'authentic recovered 2012 wrestler banks, nearest-neighbour 41% source scaling',
             'actor_count':38,'first_pass_poses':len(pass_ids),'native_capacity_max_slot':MAX_NATIVE_SLOT,
             'within_native_capacity':sum(a['within_cp409_capacity'] for a in report),
             'low_spare_slots_used':list(LOW_SPARE_SLOTS),
             'awaiting_capacity_expansion':sum(not a['within_cp409_capacity'] for a in report),
             'complete_native_gameplay_certified':False,'actors':report}
    (dest/'roster_staging_manifest.json').write_text(json.dumps(summary,indent=2)+'\n')
    return summary

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--banks',required=True,type=Path)
    p.add_argument('--mapping',required=True,type=Path)
    p.add_argument('--cp410-poses',required=True,type=Path)
    p.add_argument('--out',required=True,type=Path)
    p.add_argument('--only',action='append')
    a=p.parse_args()
    x=stage(a.banks,a.mapping,a.out,a.cp410_poses,set(a.only) if a.only else None)
    print(json.dumps({k:v for k,v in x.items() if k!='actors'},indent=2))
