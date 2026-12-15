#!/usr/bin/env python3
"""Source-only roster production report. No native gameplay readiness inference."""
import argparse,csv,json
from pathlib import Path
from collections import Counter

def summarize(animation_table,actors):
    results=[]
    for a in actors:
        sprite=a['frames'];counts=Counter();total=0;full=0;paired_full=0;partial=0
        for anim in animation_table:
            flags=[sprite[i]['is_placeholder'] for i in anim['frames']]
            total+=len(flags)-sum(flags)
            if not any(flags):
                full+=1
                if 0<=anim['opposing_animation']<len(animation_table):paired_full+=1
            elif not all(flags):partial+=1
        for f in sprite:
            counts['placeholder_sprite_ids' if f['is_placeholder'] else 'real_sprite_ids']+=1
        results.append({
            'actor':a['name'],
            'available_source_frame_positions':total,
            'placeholder_frame_positions':sum(t['frame_count'] for t in animation_table)-total,
            'full_source_clip_definitions':full,
            'partial_source_clip_definitions':partial,
            'wholly_placeholder_clip_definitions':len(animation_table)-full-partial,
            'full_source_clips_with_inrange_opponent':paired_full,
            **dict(counts),
            'complete_native_actor':False,
            'timing_source_gameplay_certified':False,
            'independent_AI_certified':False})
    return results

def run(catalogue,actor_file,out):
    anim=json.loads(catalogue.read_text())['animations']
    actors=json.loads(actor_file.read_text())['actors']
    rows=summarize(anim,actors)
    out.mkdir(parents=True,exist_ok=True)
    (out/'CP443_38_ACTOR_COVERAGE.json').write_text(json.dumps(rows,indent=2)+'\n')
    with (out/'CP443_38_ACTOR_COVERAGE.csv').open('w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=rows[0].keys());writer.writeheader();writer.writerows(rows)
    assert len(rows)==38
    assert sum(x['available_source_frame_positions'] for x in rows)==60667
    assert sum(x['placeholder_frame_positions'] for x in rows)==40755
    assert sum(x['full_source_clip_definitions'] for x in rows)==6607
    return rows
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('catalogue',type=Path)
    p.add_argument('actor_file',type=Path);p.add_argument('out',type=Path)
    a=p.parse_args();rows=run(a.catalogue,a.actor_file,a.out)
    print('actors',len(rows),'drawable clips',sum(r['full_source_clip_definitions'] for r in rows))
