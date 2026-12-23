#!/usr/bin/env python3
"""Read source authentic clip metadata, never infer native combat pairs."""
import csv,json,re,struct,argparse
from collections import defaultdict
from pathlib import Path
REC=struct.Struct('<HIHHHHHHhhHH')
HDR=struct.Struct('<8sII')

def build(src,dest):
    src=Path(src);dest=Path(dest);dest.mkdir(parents=True,exist_ok=True)
    groups=json.loads((src/'swfrm_groups.json').read_text())
    group_ids={a['group']:a['id'] for a in groups}
    idle={r['group']:r['source_sprite_name'][:-4]
          for r in csv.DictReader((src/'retro_wrestler_idle_source_geometry.csv').open())
          if r['source_sprite_name'].endswith('Idle')}
    sequences=list(csv.DictReader((src/'retro_move_factory_source_sequences.csv').open()))
    raw=(src/'swfrm_frames.bin').read_bytes()
    magic,n,actors=HDR.unpack_from(raw)
    if magic!=b'SWFRM01\0' or actors!=25 or len(raw)!=HDR.size+n*REC.size:
        raise ValueError('source-index integrity or actor count')
    ordinals=defaultdict(set)
    for r in struct.iter_unpack(REC.format,raw[HDR.size:]):
        ordinals[(r[0],r[1])].add(r[2])
    stems=defaultdict(lambda:defaultdict(list))
    for row in sequences:
        group=row['original_actor_group'];name=row['source_sprite_name']
        prefix=idle.get(group)
        if not prefix or not name.lower().startswith(prefix.lower()):continue
        tail=name[len(prefix):]
        tag=next((x for x in ('Performing','Perform','In') if tail.startswith(x)),None)
        if not tag:continue
        stem=re.sub(r'(Foreground2|Foreground|Fore|FG)$','',tail[len(tag):],flags=re.I)
        if not stem:continue
        role='attacker' if tag.startswith('Perform') else 'receiver'
        sprite_id=int(row['source_sprite_id']);frames=int(row['source_frames'])
        if ordinals[(group_ids[group],sprite_id)]!=set(range(frames)):
            raise ValueError(f'authentic source-frame ordinal mismatch: {group}/{name}')
        stems[stem.lower()][role].append((group,name,sprite_id,frames,stem))
    pairs=[]
    for stem,bucket in sorted(stems.items()):
        for a in bucket['attacker']:
            for b in bucket['receiver']:
                if a[0]==b[0]:continue
                pairs.append({'move_stem':a[4],'attacker_group':a[0],
                    'attacker_source_name':a[1],'attacker_source_id':a[2],
                    'attacker_source_frames':a[3],'receiver_group':b[0],
                    'receiver_source_name':b[1],'receiver_source_id':b[2],
                    'receiver_source_frames':b[3],
                    'source_frame_count_match':int(a[3]==b[3]),
                    'source_name_match':'candidate',
                    'source_pair_authentication':'not_verified',
                    'timing':'not_verified','contact':'not_verified',
                    'universal_move_id':'unmapped'})
    if not pairs:raise ValueError('No source pairs')
    with (dest/'source_pair_candidates.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(pairs[0]));w.writeheader();w.writerows(pairs)
    bears=[p for p in pairs if p['move_stem'].lower()=='bearhug' and
           p['attacker_source_name']=='spr_SmashPerformBearHug' and
           p['receiver_source_name'] in ('spr_animalInBearHug','spr_hawkInBearHug') and
           p['source_frame_count_match']]
    if len(bears)!=2:raise ValueError('Expected two authentic Bear Hug source-name counterparts')
    result={'actors':actors,'source_frames':n,'source_sequences':len(sequences),
            'name_matched_candidates':len(pairs),
            'equal_count_candidates':sum(p['source_frame_count_match'] for p in pairs),
            'bear_hug_review_candidates':bears,
            'authenticated_gameplay_pairs':0}
    (dest/'source_pair_audit.json').write_text(json.dumps(result,indent=2)+'\n')
    return result

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('input_dir');p.add_argument('output_dir')
    a=p.parse_args();print(json.dumps(build(a.input_dir,a.output_dir),indent=2))
