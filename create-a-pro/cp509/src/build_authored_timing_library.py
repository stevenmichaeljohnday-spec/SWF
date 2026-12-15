#!/usr/bin/env python3
"""Join CP488 verified original SPRT rates to CP502 source-name candidates and
CP508 approved original-ordinal frames. This NEVER asserts live runtime timing
or correct attacker/recipient pairing.
"""
import argparse,csv,hashlib,json,math,collections
from pathlib import Path
TICKS=[0,1,2,3,4,5,6,7,8,9,10,12,15,20,30,45,59]

def load_csv(p):
 with open(p,encoding='utf-8',newline='') as f:return list(csv.DictReader(f))

def default_at(tick,speed,kind,frames):
 value=math.floor(tick*(speed/60.0 if kind==0 else speed)+1e-10)
 return str(value) if 0<=value<frames else 'OUT_OF_SOURCE_RANGE'

def main():
 a=argparse.ArgumentParser();a.add_argument('--rates',required=True);a.add_argument('--pairs',required=True);a.add_argument('--geometry',required=True);a.add_argument('--out',required=True);args=a.parse_args()
 out=Path(args.out);out.mkdir(parents=True,exist_ok=True)
 rate_rows=load_csv(args.rates);pair_rows=load_csv(args.pairs)
 with open(args.geometry,encoding='utf-8') as f:geometry=json.load(f)
 if len(rate_rows)!=18893 or len(pair_rows)!=846 or len(geometry)!=846:raise ValueError('Input source volume changed')
 by_id={int(r['sprite_id']):r for r in rate_rows}
 if len(by_id)!=18893:raise ValueError('duplicate sprite IDs in original rate catalogue')
 by_candidate={int(x['source_candidate']):x for x in geometry}
 if set(by_candidate)!=set(range(846)):raise ValueError('approved geometry candidate map incomplete')
 records=[];traces=[];c=collections.Counter();missing=[];mismatch=[]
 for pair in pair_rows:
  i=int(pair['candidate_index']);g=by_candidate[i]
  if g['actor_group']!=pair['actor_group'] or g['source_stem']!=pair['move_stem']:
   mismatch.append(i);continue
  for lane,prefix in ((0,'recipient'),(1,'performer')):
   sid=int(pair[f'{prefix}_sprite_id']);rate=by_id.get(sid)
   if rate is None:missing.append(sid);continue
   original_name=pair[f'{prefix}_name_candidate'];frames=int(pair[f'{prefix}_frames'])
   if rate['sprite_name']!=original_name or int(rate['source_frames'])!=frames:
    mismatch.append(i);continue
   found=[f['ordinal'] for f in g['frames'] if int(f['lane'])==lane]
   if len(found)!=frames or sorted(found)!=list(range(frames)):
    mismatch.append(i);continue
   kind=int(rate['source_sprite_speed_type']);speed=float(rate['source_sprite_speed']);rate_type=rate['source_speed_units']
   if kind not in (0,1) or not math.isfinite(speed) or speed<0:raise ValueError((i,sid,kind,speed))
   if (kind==0 and rate_type!='frames_per_second') or (kind==1 and rate_type!='frames_per_game_frame'):raise ValueError('unit mismatch')
   per_tick=speed/60 if kind==0 else speed
   r={'candidate_index':i,'actor_group':pair['actor_group'],'source_stem':pair['move_stem'],'lane':lane,
      'lane_name_hint':prefix,'original_sprite_id':sid,'original_sprite_name':original_name,
      'source_frames':frames,'original_source_speed':format(speed,'.12g'),'speed_mode':rate_type,
      'authored_default_frames_per_game_tick':format(per_tick,'.12g'),'source_game_fps':60,
      'default_first_out_of_range_tick':math.ceil(frames/per_tick) if per_tick>0 else 'never_advances',
      'runtime_image_speed_overrides_verified':False,'pair_role_authenticated':False,
      'paired_timing_authenticated':False,'original_ordinal_geometry_locked':True}
   records.append(r);c[rate_type]+=1;c['lane_'+prefix]+=1
   trace={'candidate_index':i,'lane':lane,'original_sprite_id':sid}
   trace.update({f'tick_{tick:02d}':default_at(tick,speed,kind,frames) for tick in TICKS})
   traces.append(trace)
 if missing or mismatch or len(records)!=1692 or len(traces)!=1692:raise ValueError({'missing_ids':missing[:10],'candidate_mismatches':mismatch[:10],'records':len(records)})
 def write_csv(path,rows):
  with open(path,'w',encoding='utf-8',newline='') as f:
   w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
 write_csv(out/'original_source_authored_rate_1692_clips.csv',records)
 write_csv(out/'original_source_default_tick_trace_1692_clips.csv',traces)
 asym=[]
 for i in range(846):
  r0,r1=records[2*i:2*i+2]
  assert r0['candidate_index']==r1['candidate_index']==i
  a0=float(r0['authored_default_frames_per_game_tick']);a1=float(r1['authored_default_frames_per_game_tick'])
  if abs(a0-a1)>1e-9:asym.append({'candidate':i,'actor_group':r0['actor_group'],'source_stem':r0['source_stem'],'lane0_rate':r0['authored_default_frames_per_game_tick'],'lane1_rate':r1['authored_default_frames_per_game_tick']})
 if asym:write_csv(out/'default_rate_asymmetry_NOT_sync_proof.csv',asym)
 report={'classification':'AUTHENTIC_SOURCE_AUTHORED_RESOURCE_RATES_ONLY_NOT_LIVE_TIMING',
 'source_rate_archive':'CP488 original GameMaker SPRT field speed+68 and type+72; game FPS 60 from GEN8',
 'source_rate_records':len(rate_rows),'source_candidates':len(pair_rows),'approved_geometry_sheets_checked':len(geometry),
 'source_clip_records_joined':len(records),'missing_source_rate_ids':len(missing),'name_count_geometry_mismatches':len(mismatch),
 'original_speed_unit_counts':dict(c),'different_lane_default_rates':len(asym),
 'source_names_may_not_be_true_performer_recipient_roles':True,
 'runtime_image_speed_effective_timing_authenticated':False,
 'looping_or_duration_authenticated':False,'cross_wrestler_synchronization_authenticated':False,
 'note':'Each lane is sampled independently using original authored resource speed. Out of range is reported, NEVER clipped, repeated, looped, or artificially held.',
 'input_sha256':{Path(p).name:hashlib.sha256(Path(p).read_bytes()).hexdigest() for p in (args.rates,args.pairs,args.geometry)}}
 (out/'authored_timing_join_report.json').write_text(json.dumps(report,indent=2)+'\n')
 print('SWF509_SOURCE_AUTHORED_TIMING_JOIN_PASS',len(records),'clips',len(pair_rows),'pairs',len(asym),'unequal default rates')
 return report
if __name__=='__main__':main()
