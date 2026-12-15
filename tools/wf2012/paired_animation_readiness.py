#!/usr/bin/env python3
"""Audit exact source-frame availability for reciprocal 2012 animations.

Requires privately supplied animation catalog, 38-slot roster manifest and
per-actor staged source/native pose manifests. Produces analysis only;
neither source MoveID-to-animation linkage nor timing is established.
"""
import argparse,json
from pathlib import Path

def audit(animation_path,manifest_path,stages_dir):
    anims=json.loads(Path(animation_path).read_text())
    ad={a['id']:a for a in anims}
    roster=json.loads(Path(manifest_path).read_text())['actors']
    results=[]
    for actor in roster:
        slot=int(actor['proposed_slot']);key=actor['stable_key']
        stage=json.loads((Path(stages_dir)/key/'source_to_native_manifest.json').read_text())
        source_pose={int(p['source_id']):int(p['pose']) for p in stage if p['status']=='staged'}
        for a in anims:
            partner=ad.get(a['opposing_anim'])
            if not partner or partner['opposing_anim']!=a['id'] or a['id']>partner['id']:
                continue
            att=a['frame_sprite_ids'];vic=partner['frame_sprite_ids']
            placeholder_a=sum("none_sprite" in str(x).lower() for x in a.get("frame_files",[]))
            placeholder_b=sum("none_sprite" in str(x).lower() for x in partner.get("frame_files",[]))
            matched_a=sum(x in source_pose for x in att)
            matched_b=sum(x in source_pose for x in vic)
            results.append(dict(slot=slot,source_character=actor['source_character'],
                attacker_anim_id=a['id'],attacker_name=a['name'],
                victim_anim_id=partner['id'],victim_name=partner['name'],
                attacker_frames=len(att),attacker_frames_in_native=matched_a,
                victim_frames=len(vic),victim_frames_in_native=matched_b,
                attacker_missing_sprite_ids=sorted(set(att)-set(source_pose)),
                victim_missing_sprite_ids=sorted(set(vic)-set(source_pose)),
                both_complete=(matched_a==len(att) and matched_b==len(vic)),
                contains_source_placeholder=bool(placeholder_a or placeholder_b),
                attacker_placeholder_frames=placeholder_a,victim_placeholder_frames=placeholder_b,
                actual_timing_verified=False,
                source_move_to_animation_link_verified=False,gameplay_certified=False))
    return results
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--animations',required=True)
    p.add_argument('--manifest',required=True)
    p.add_argument('--stages',required=True)
    p.add_argument('--out',required=True)
    a=p.parse_args()
    rows=audit(a.animations,a.manifest,a.stages)
    totals={'actor_pair_checks':len(rows),
        'complete_pair_checks':sum(r['both_complete'] for r in rows),
        'unique_pairs':len({r['attacker_anim_id'] for r in rows}),
        'pairs_with_source_placeholder':len({r['attacker_anim_id'] for r in rows if r['contains_source_placeholder']}),
        'actors':len({r['slot'] for r in rows})}
    Path(a.out).write_text(json.dumps({'counts':totals,'pairs':rows},indent=2)+'\n')
    print(json.dumps(totals))
