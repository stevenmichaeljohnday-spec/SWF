#!/usr/bin/env python3
"""Read original GameMaker CODE/SCPT/SPRT/GEN8 source metadata.
Only use with user-owned data.win. NEVER infer gameplay image_speed,
attacker/victim synchronization, source timing or collision from metadata.
"""
import argparse,csv,hashlib,json,math,re,struct
from collections import Counter
from pathlib import Path
U32=struct.Struct('<I')
CODE_ENTRY=struct.Struct('<IIIiI')
TARGETS=(
 'state_wrestler_performing_bear_hug',
 'scr_getCurrentStateFrame',
 'scr_spawnHitbox',
 'scr_clearWrestlerHitboxes',
 'scr_isSpriteAllowedToHaveNon60FPSAnimationSpeed',
 'correct_animation_speed_inconsistencies_across_all_wrestler_sprites',
 'scr_isSpriteIdentifierAllowedToHaveUniqueFrameCount',
 'scr_isSpriteIdentifierAllowedToHaveUniqueFrameSizes'
)
def u32(b,p):
 if p<0 or p+4>len(b):raise ValueError('truncated uint32')
 return U32.unpack_from(b,p)[0]
def name_at(b,p):
 if p>=len(b):raise ValueError('string pointer out of range')
 q=b.find(b'\0',p,min(len(b),p+16384))
 if q<0:raise ValueError('unterminated source string')
 return b[p:q].decode('utf-8')
def chunks(b):
 if len(b)<8 or b[:4]!=b'FORM' or u32(b,4)!=len(b)-8:raise ValueError('FORM header/size')
 d={};p=8
 while p<len(b):
  if p+8>len(b):raise ValueError('truncated chunk header')
  key=b[p:p+4].decode('ascii');size=u32(b,p+4);start=p+8;end=start+size
  if key in d or end>len(b) or not re.fullmatch('[A-Z0-9]{4}',key):
   raise ValueError('invalid chunk')
  d[key]=(start,end);p=end
 if p!=len(b):raise ValueError('trailing bytes')
 return d
def pointers(b,loc,element_size):
 start,end=loc;count=u32(b,start)
 if count>100000 or start+4+4*count>end:raise ValueError('pointer directory')
 result=[u32(b,start+4+4*i) for i in range(count)]
 if len(set(result))!=len(result) or any(x<start+4+4*count or x+element_size>end for x in result):
  raise ValueError('resource pointer invalid')
 return result
def recover(data,folder):
 b=memoryview(data).tobytes();d=chunks(b)
 for k in ('CODE','SCPT','SPRT','GEN8','ROOM'):
  if k not in d:raise ValueError('missing '+k)
 code_p=pointers(b,d['CODE'],CODE_ENTRY.size)
 script_p=pointers(b,d['SCPT'],8)
 sprt_p=pointers(b,d['SPRT'],88)
 scripts={name_at(b,u32(b,p)):dict(id=i,offset=p) for i,p in enumerate(script_p)}
 entries={}
 for i,p in enumerate(code_p):
  np,size,flags,delta,locals_=CODE_ENTRY.unpack_from(b,p)
  name=name_at(b,np);pos=p+12+delta
  directory_end=d['CODE'][0]+4+4*len(code_p)
  if size>16*1024*1024 or pos<directory_end or pos>=d['CODE'][1] or pos+size>d['CODE'][1]:
   raise ValueError('invalid CODE span '+name)
  entries[name]=dict(id=i,entry=p,start=pos,size=size,flags=flags,locals=locals_)
 folder=Path(folder);(folder/'metadata').mkdir(parents=True,exist_ok=True)
 donor=folder/'private/original_gml_code_spans';donor.mkdir(parents=True,exist_ok=True)
 script_rows=[]
 for wanted in TARGETS:
  hits=[(n,entries[n]) for n in ('gml_GlobalScript_'+wanted,'gml_Script_'+wanted) if n in entries]
  if not hits:raise ValueError('missing original CODE '+wanted)
  primary=next(((n,e) for n,e in hits if n.startswith('gml_Script_')),hits[0])
  n,e=primary
  if any(x['start']!=e['start'] or x['size']!=e['size'] for _,x in hits):
   raise ValueError('source CODE alias mismatch')
  raw=b[e['start']:e['start']+e['size']]
  if not raw:raise ValueError('empty source CODE')
  filename=wanted+'.gml_bytecode.bin'
  (donor/filename).write_bytes(raw)
  script_rows.append(dict(source_script=wanted,script_id=scripts.get(wanted,{}).get('id'),
      source_code_offset=e['start'],original_byte_count=e['size'],
      original_sha256=hashlib.sha256(raw).hexdigest(),original_code_aliases=len(hits),
      private_file='private/original_gml_code_spans/'+filename,
      source_bytecode_verified=True,decoded_behavior=False,
      original_move_timing_verified=False,original_contact_verified=False))
 room_count=u32(b,d['GEN8'][0]+128)
 if room_count!=u32(b,d['ROOM'][0]) or not 1<=room_count<10000:
  raise ValueError('GEN8 ROOM count mismatch')
 fps_offset=d['GEN8'][0]+128+4+4*room_count+5*8
 if fps_offset+4>d['GEN8'][1]:raise ValueError('GEN8 FPS offset')
 fps=struct.unpack_from('<f',b,fps_offset)[0]
 if not math.isfinite(fps) or not 1<=fps<=1000:raise ValueError('GEN8 FPS invalid')
 speeds=[]
 for i,p in enumerate(sprt_p):
  speed=struct.unpack_from('<f',b,p+68)[0];mode=u32(b,p+72);frames=u32(b,p+84)
  if not math.isfinite(speed) or not 0<=speed<=500 or mode not in (0,1) or not 1<=frames<=65535:
   raise ValueError('SPRT original speed/frame invalid at '+str(i))
  speeds.append(dict(source_sprite_id=i,source_sprite_name=name_at(b,u32(b,p)),
      original_sprite_offset=p,original_frame_count=frames,original_speed=speed,
      original_speed_mode=mode,
      speed_units='frames_per_second' if mode==0 else 'frames_per_game_frame',
      authored_default_frames_per_game_step=(speed/fps if mode==0 else speed),
      source_runtime_image_speed='unverified',effective_move_timing='unverified'))
 with (folder/'metadata/CP488_original_sprite_speeds.csv').open('w',newline='') as f:
  writer=csv.DictWriter(f,fieldnames=list(speeds[0]));writer.writeheader();writer.writerows(speeds)
 speed_by_id={r['source_sprite_id']:r for r in speeds}
 report=dict(source_data_win_bytes=len(b),source_data_win_sha256=hashlib.sha256(b).hexdigest(),
   source_CODE_entries=len(code_p),source_SCPT_entries=len(script_p),source_SPRT_entries=len(sprt_p),
   source_game_fps=fps,original_game_fps_file_offset=fps_offset,
   source_speed_mode_counts=dict(frames_per_second=sum(x['original_speed_mode']==0 for x in speeds),
      frames_per_game_frame=sum(x['original_speed_mode']==1 for x in speeds)),
   bear_hug_original_rates=[speed_by_id[s] for s in (16131,4737,3935)],
   actual_wrestler_state_timing_verified=False,actual_contact_verified=False,
   source_runtime_bytecode_spans=script_rows)
 (folder/'metadata/CP488_recovered_runtime_provenance.json').write_text(json.dumps(report,indent=2)+'\n')
 return report
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('data_win',type=Path);p.add_argument('output_dir',type=Path)
 a=p.parse_args();r=recover(a.data_win.read_bytes(),a.output_dir)
 print(json.dumps({k:r[k] for k in ['source_CODE_entries','source_SCPT_entries','source_SPRT_entries','source_game_fps','source_speed_mode_counts','bear_hug_original_rates']},indent=2))
