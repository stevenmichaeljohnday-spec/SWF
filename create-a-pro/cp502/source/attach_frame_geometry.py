#!/usr/bin/env python3
"""Source-only geometry crosswalk for paired-name candidate records."""
import argparse
import collections
import csv
import hashlib
import json
from pathlib import Path

ap=argparse.ArgumentParser()
ap.add_argument('frames',type=Path)
ap.add_argument('candidates',type=Path)
ap.add_argument('output',type=Path)
a=ap.parse_args()
candidates=list(csv.DictReader(a.candidates.open(newline='',encoding='utf8')))
roles={}
for r in candidates:
    i=int(r['candidate_index'])
    for kind,idfield,nfield,frames in [('in','recipient_sprite_id','recipient_name_candidate','recipient_frames'),('counterpart','performer_sprite_id','performer_name_candidate','performer_frames')]:
        sid=int(r[idfield]); key=(i,kind)
        assert key not in roles
        roles[key]=(sid,r[nfield],r['actor_group'],int(r[frames]))
used_ids={value[0] for value in roles.values()}
frames=collections.defaultdict(list)
with a.frames.open(newline='',encoding='utf8') as f:
    for row in csv.DictReader(f):
        sid=int(row['sprite_id'])
        if sid in used_ids:frames[sid].append(row)
for sid,r in frames.items():
    r.sort(key=lambda x:int(x['ordinal']))
    assert [int(f['ordinal']) for f in r]==list(range(len(r))), f'gap for {sid}'
    assert len({f['group_name'] for f in r})==1
head=['candidate_index','actor_group','move_stem','role_name_hint','sprite_id','sprite_name','ordinal','texture_id','source_x','source_y','source_w','source_h','offset_x','offset_y','canvas_w','canvas_h','potential_placeholder_1x1']
path=a.output/'candidate_source_frame_geometry.csv'
count=0; placeholders=0
with path.open('w',newline='',encoding='utf8') as f:
    writer=csv.DictWriter(f,fieldnames=head);writer.writeheader()
    for r in candidates:
        for role,idfield,framefield in [('in','recipient_sprite_id','recipient_frames'),('counterpart','performer_sprite_id','performer_frames')]:
            sid=int(r[idfield]); sr=frames.get(sid)
            assert sr is not None and len(sr)==int(r[framefield]), f'missing/wrong frame: {sid}'
            for x in sr:
                assert x['group_name']==r['actor_group']
                assert x['sprite_name']==(r['recipient_name_candidate'] if role=='in' else r['performer_name_candidate'])
                one_by_one=int(x['source_w'])==1 and int(x['source_h'])==1
                values={'candidate_index':r['candidate_index'],'actor_group':r['actor_group'],'move_stem':r['move_stem'],
                    'role_name_hint':role,'sprite_id':sid,'sprite_name':x['sprite_name'],
                    'ordinal':x['ordinal'],'texture_id':x['texture_id'],
                    'source_x':x['source_x'],'source_y':x['source_y'],
                    'source_w':x['source_w'],'source_h':x['source_h'],
                    'offset_x':x['offset_x'],'offset_y':x['offset_y'],
                    'canvas_w':x['canvas_w'],'canvas_h':x['canvas_h'],
                    'potential_placeholder_1x1':str(one_by_one).lower()}
                writer.writerow(values);count+=1;placeholders+=one_by_one
assert count==sum(int(r['recipient_frames'])+int(r['performer_frames']) for r in candidates)
report={'candidates':len(candidates),'unique_source_sprites':len(used_ids),'source_frame_rows':count,
    'source_frame_1x1_rows':placeholders,'source_frame_geometry_hash':hashlib.sha256(path.read_bytes()).hexdigest(),
    'input_source_frame_crosswalk_sha256':hashlib.sha256(a.frames.read_bytes()).hexdigest(),
    'verified_frame_timing':False,'verified_paired_role_animation':False,'verified_source_alpha_semantics':False}
(a.output/'frame_geometry_report.json').write_text(json.dumps(report,indent=2,sort_keys=True)+'\n')
print(json.dumps(report,sort_keys=True))
