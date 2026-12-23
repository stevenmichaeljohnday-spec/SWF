#!/usr/bin/env python3
"""CP497 source-name donor inventory. Names are discovery evidence, not move certification."""
import argparse,csv,collections,hashlib,json,re
from pathlib import Path

ENV={
 'arena_or_stage':r'arena|stage|^spr_(warehouse|beach|japan|nwa|hammerstein|school|hoc_|rwe|srf_|tmga)',
 'ring_and_ropes':r'ring|rope|turnbuckle|apron|corner|mat',
 'crowd_and_scenery':r'crowd|audience|spectator|banner|background|floor|fence|light|wall|obstruction|curtain',
 'entrance':r'entrance|ringintro|entry',
 'prop_or_weapon':r'chair|table|kendo|microphone|belt|weapon|barricade|steps|trashcan|fireextinguisher',
 'interface':r'^spr_(menu_|hud|gameover|promo|button|font_)',
 'debug_or_controller':r'controller|debug|hitbox|hurtbox|marker|boundingbox|test',
}
MOVE={
 'suplex':r'suplex','slam':r'slam|powerbomb|powerslam|spinebust',
 'submission':r'clutch|chokehold|bostoncrab|leglock|kimura|bearhug|headlock|armbar|armlock|figurefour',
 'strike':r'punch|kick|elbow|lariat|clothesline|headbutt|uppercut|knee',
 'aerial':r'fromtb|springboard|diving|moonsault|crossbody|turnbuckle',
 'defensive':r'kickout|breakout|counter|block|dodge|hitstun|reversal',
 'grapple':r'tieup|grapple|armrestrain|throw|irishwhip',
 'pin':r'pinfall|pinattempt|kickout|sunsetpin|onehandpin',
}
FIELDS=['sprite_id','sprite_name','source_frames','source_sprite_speed','source_sprite_speed_type',
 'indexed_actor_count','indexed_frame_count','source_class','discovery_tags','move_name_candidates',
 'source_evidence','runtime_verified']
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def build(sprites,sequences,output):
 sprites=Path(sprites);sequences=Path(sequences);output=Path(output);output.mkdir(parents=True,exist_ok=True)
 records={}
 for r in csv.DictReader(sprites.open(newline='',encoding='utf8')):
  i=int(r['sprite_id']);n=r['sprite_name'];frames=int(r['source_frames']);mode=int(r['source_sprite_speed_type'])
  if i in records or not n or any(c in n for c in '\r\n\t,') or frames<0 or mode not in(0,1):
   raise ValueError('malformed or duplicate SPRT')
  float(r['source_sprite_speed']);records[i]=r
 if sorted(records)!=list(range(len(records))):raise ValueError('noncontiguous SPRT IDs')
 indexed=collections.defaultdict(dict)
 for r in csv.DictReader(sequences.open(newline='',encoding='utf8')):
  i=int(r['sprite_id']);actor=int(r['actor_id']);n=int(r['indexed_frames'])
  if i not in records or actor<0 or actor in indexed[i] or n!=int(r['authored_frames']) or n!=int(records[i]['source_frames']) or int(r['missing_ordinals']) or int(r['timing_status']):
   raise ValueError('unverified or duplicate actor-index join')
  indexed[i][actor]=n
 kinds=collections.Counter();tags_count=collections.Counter();moves_count=collections.Counter()
 with (output/'CP497_all_source_sprite_inventory.csv').open('w',newline='',encoding='utf8') as f, \
      (output/'CP497_nonwrestler_discovery.csv').open('w',newline='',encoding='utf8') as g, \
      (output/'CP497_actor_move_name_candidates.csv').open('w',newline='',encoding='utf8') as h:
  a=csv.DictWriter(f,fieldnames=FIELDS);a.writeheader()
  b=csv.writer(g);b.writerow(['sprite_id','sprite_name','source_frames','candidate_tags','source_evidence','verified_arena'])
  c=csv.writer(h);c.writerow(['actor_id','sprite_id','sprite_name','candidate_move_tags','source_evidence','verified_move'])
  for i,row in sorted(records.items()):
   actors=indexed.get(i,{});name=row['sprite_name']
   tags=[] if actors else [k for k,p in ENV.items() if re.search(p,name,re.I)]
   moves=[k for k,p in MOVE.items() if re.search(p,name,re.I)] if actors else []
   kind='wrestler_indexed' if actors else 'nonwrestler_unassigned'
   kinds[kind]+=1;tags_count.update(tags);moves_count.update(moves)
   a.writerow({'sprite_id':i,'sprite_name':name,'source_frames':row['source_frames'],
    'source_sprite_speed':row['source_sprite_speed'],'source_sprite_speed_type':row['source_sprite_speed_type'],
    'indexed_actor_count':len(actors),'indexed_frame_count':sum(actors.values()),
    'source_class':kind,'discovery_tags':';'.join(tags),'move_name_candidates':';'.join(moves),
    'source_evidence':'SPRT_header+native_index' if actors else 'SPRT_header_only','runtime_verified':'false'})
   if not actors:b.writerow([i,name,row['source_frames'],';'.join(tags),'source_name_only','false'])
   else:
    for actor in sorted(actors):c.writerow([actor,i,name,';'.join(moves),'source_name_only','false'])
 summary={'schema_version':1,'scope':'Donor sprite archival discovery only',
  'source_sprite_csv_sha256':digest(sprites),'source_index_csv_sha256':digest(sequences),
  'original_sprt_resources':len(records),'native_indexed_unique_sprites':sum(bool(v) for v in indexed.values()),
  'native_indexed_wrestler_sequences':sum(map(len,indexed.values())),
  'nonwrestler_unassigned_sprite_resources':kinds['nonwrestler_unassigned'],
  'source_classes':dict(kinds),'nonwrestler_name_discovery_tags_nonexclusive':dict(sorted(tags_count.items())),
  'wrestler_move_name_candidate_tags_nonexclusive':dict(sorted(moves_count.items())),
  'arena_layouts_assembled':0,'gameplay_moves_authenticated':0,
  'original_scene_room_background_audio_resource_inventory_complete':False,
  'original_source_image_speed_overrides_verified':False,
  'proof_limit':'SPRT source names/default frames only; arena assembly, move rules and runtime timing unverified'}
 (output/'CP497_inventory_summary.json').write_text(json.dumps(summary,indent=2,sort_keys=True)+'\n')
 return summary
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--sprites',type=Path,required=True)
 p.add_argument('--sequences',type=Path,required=True);p.add_argument('--output',type=Path,required=True)
 a=p.parse_args();print(json.dumps(build(a.sprites,a.sequences,a.output),indent=2))
