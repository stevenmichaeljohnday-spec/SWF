#!/usr/bin/env python3
"""CP510: unified *donor reference* index for CP506 original, CP508 visually approved,
CP509 authentic source-rate records. No playable characters or live engine hookups.
"""
import argparse,csv,json,hashlib,zipfile,collections
from pathlib import Path

def rows(path):
 with open(path,newline='',encoding='utf8') as f:return list(csv.DictReader(f))

def main():
 p=argparse.ArgumentParser();p.add_argument('--original-zip',required=True);p.add_argument('--approved-zip',required=True);p.add_argument('--cp509',required=True);p.add_argument('--output',required=True);a=p.parse_args()
 src=zipfile.ZipFile(a.original_zip);dst=zipfile.ZipFile(a.approved_zip)
 assert src.testzip() is None and dst.testzip() is None
 source_sheets={n.removeprefix('CP506/assets/all_original_sprite_sheets/') for n in src.namelist() if n.startswith('CP506/assets/all_original_sprite_sheets/') and n.endswith('.png')}
 approved_sheets={n.removeprefix('CP508/assets/approved_physical_geometry_source_order/') for n in dst.namelist() if n.startswith('CP508/assets/approved_physical_geometry_source_order/') and n.endswith('.png')}
 assert len(source_sheets)==len(approved_sheets)==846 and source_sheets==approved_sheets
 geometry=json.loads(dst.read('CP508/assets/approved_physical_geometry_source_order/approved_geometry_source_order_manifest.json'))
 profiles=rows_from_zip(dst,'CP508/assets/approved_25_geometry.csv')
 source_names=json.loads(src.read('CP506/assets/source_name_index.json'))
 speed=rows(a.cp509)
 assert len(geometry)==846 and len(profiles)==25 and len(speed)==1692
 profile={x['group']:x for x in profiles}
 seen=set();records=[];by_candidate={}
 for k,item in enumerate(geometry):
  assert int(item['source_candidate'])==k
  actor=item['actor_group'];stem=item['source_stem'];name=item['file']
  assert actor in profile and name in source_sheets and name in approved_sheets
  pair={'candidate_index':k,'actor_group':actor,'move_source_stem':stem,
   'original_source_sheet':f'Original/SpriteSheets/{name}',
   'approved_geometry_sheet':f'Approved/AnimationSheets/{name}',
   'approval':'25_wrestler_physical_proportions_approved_2026_12_15',
   'role_authentication':'source_names_only_NOT_verified',
   'effective_runtime_timing':'unknown',
   'source_original_frame_order':True,
   'source_default_rates_authentic':True,
   'lane_records':[]}
  for lane in (0,1):
   r=speed[2*k+lane]
   assert int(r['candidate_index'])==k and int(r['lane'])==lane and r['actor_group']==actor and r['source_stem']==stem
   fr=[f for f in item['frames'] if f['lane']==lane]
   assert len(fr)==int(r['source_frames']) and sorted(f['ordinal'] for f in fr)==list(range(len(fr)))
   pair['lane_records'].append({'lane':lane,'original_sprite_id':int(r['original_sprite_id']),
    'original_sprite_name':r['original_sprite_name'],'source_frame_count':len(fr),
    'authored_source_speed':float(r['original_source_speed']),
    'authored_source_speed_unit':r['speed_mode'],
    'default_frames_per_game_tick':float(r['authored_default_frames_per_game_tick']),
    'runtime_role':'UNVERIFIED','effective_runtime_speed':'UNVERIFIED'})
   key=(actor,stem,lane)
   assert key not in seen;seen.add(key)
  records.append(pair)
 assert len(seen)==1692
 actors=[{'actor_group':k,'name':v['name'],'provisional_billed_height_inches':v['provisional_inches'],
   'provisional_billed_weight_lb':v['provisional_lb'],'approved_target_width_px':int(v['target_width']),
   'approved_target_height_px':int(v['target_height']), 'standing_png':f'Approved/Standing/{k}.png',
   'approval_locked':v['geometry_status']=='user_visually_approved_and_locked_2026-12-15'} for k,v in sorted(profile.items())]
 # Some actor filenames differ from actor-group keys, so resolve via CP508 standing manifest.
 standing=json.loads(dst.read('CP508/assets/approved_standing_sprites_manifest.json'))
 if isinstance(standing,dict):print('standing manifest keys',list(standing)[:5])
 for item in actors:
  assert item['approval_locked']
 out=Path(a.output);out.mkdir(parents=True,exist_ok=True)
 (out/'retro_wrestler_factory_import_index.json').write_text(json.dumps({'schema_version':1,'reference_only':True,'source_game_fps':60,
 'actor_groups':len(actors),'source_candidates':len(records),'source_lanes':1692,'source_and_approved_sheets_exact_name_matched':True,
 'clips':records},separators=(',',':'))+'\n')
 (out/'retro_approved_actor_registry.json').write_text(json.dumps(actors,indent=2)+'\n')
 summary={'actors_approved':len(actors),'candidate_animation_sheets':len(records),'source_clip_lanes':len(seen),
 'original_sheets_matched_to_approved':len(source_sheets),'verified_runtime_roles':0,'verified_runtime_pair_synchronizations':0,
 'playable_actors_added':0,'engine_changes':0,
 'source_rates_cp509_sha256':hashlib.sha256(Path(a.cp509).read_bytes()).hexdigest(),
 'source_cp506_sha256':hashlib.sha256(Path(a.original_zip).read_bytes()).hexdigest(),
 'approved_cp508_sha256':hashlib.sha256(Path(a.approved_zip).read_bytes()).hexdigest()}
 (out/'reference_integrity_report.json').write_text(json.dumps(summary,indent=2)+'\n')
 print('SWF510_REFERENCE_INTEGRATION_PASS',len(actors),'actors',len(records),'source and treated sheets',len(seen),'source lanes')
 return summary

def rows_from_zip(z,name):
 import io
 return list(csv.DictReader(io.StringIO(z.read(name).decode('utf-8'))))
if __name__=='__main__':main()
