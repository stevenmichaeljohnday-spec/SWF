#!/usr/bin/env python3
"""Preserve original GameMaker ROOM/OBJT/SCPT resource names and identifiers.
No executable code, decompilation, event triggers or gameplay equivalence inferred.
"""
import csv, struct, json
from collections import Counter, defaultdict
from pathlib import Path
BASE=Path(__file__).resolve().parents[1];ROOT=BASE.parent;E=BASE/'evidence'
db=(BASE/'private/data.win') if (BASE/'private/data.win').exists() else (ROOT/'retromania_recovered/data.win')
b=db.read_bytes();u=lambda p:struct.unpack_from('<I',b,p)[0]
chunks={};off=8
while off<len(b):
 tag=b[off:off+4].decode('ascii');n=u(off+4);chunks[tag]=(off+8,n);off+=n+8
assert off==len(b)
def entries(tag):
 at,size=chunks[tag];count=u(at);result=[]
 assert count<50000
 for k in range(count):
  p=u(at+4+4*k);ref=u(p)
  assert 0<=ref<len(b)
  name=b[ref:ref+200].split(b'\0',1)[0].decode('ascii','replace')
  assert name and all(ord(c)>=32 for c in name)
  result.append((k,p,name))
 return result
rooms=entries('ROOM');objs=entries('OBJT');scripts=entries('SCPT')
assert len(rooms)==46 and len(objs)==340 and len(scripts)==3913
with (E/'retro_arena_room_directory.csv').open('w',newline='') as f:
 w=csv.writer(f);w.writerow(['source_room_id','source_room_name','source_offset','room_type_hint','render_layers_verified','arena_geometry_verified'])
 for i,p,name in rooms:
  kind='presentation_or_menu' if any(s in name.lower() for s in ('menu','title','init','credits','cutscene','tournament','houseshow','gameover','postmatch','poundsofgold')) else ('arena_candidate' if name.startswith('rm_') else 'unclassified')
  w.writerow([i,name,p,kind,'no','no'])
with (E/'retro_arena_object_directory.csv').open('w',newline='') as f:
 w=csv.writer(f);w.writerow(['source_object_id','source_object_name','source_offset','candidate_function','behavior_verified'])
 for i,p,name in objs:
  s=name.lower()
  kind='ring_rope' if 'rope' in s else ('cage' if 'cage' in s else ('ring_controller_or_boundary' if any(x in s for x in ['ringcontroller','ringboundary','ringmarker','corner','camera','referee']) else ('arena_presentation' if any(x in s for x in ['announcer','crowd','entrance','stage','light']) else 'other')))
  w.writerow([i,name,p,kind,'no'])
state=[x for x in scripts if x[2].startswith('state_wrestler_')]
assert len(state)==403
with (E/'retro_move_factory_gameplay_states.csv').open('w',newline='') as f:
 w=csv.writer(f);w.writerow(['source_script_id','state_name','source_offset','functional_family_hint','status','native_equivalent','notes'])
 for i,p,name in state:
  n=name.lower()
  family='tag_team' if 'tag_' in n or 'team_' in n else ('pin_and_recovery' if any(t in n for t in ('pin','kickout')) else ('cage' if 'cage' in n else ('ring_transition' if any(t in n for t in ('enter_ring','exit_ring','apron')) else ('aerial' if any(t in n for t in ('from_tb','turnbuckle','spring')) else ('submission' if any(t in n for t in ('submission','clutch','lock','hold')) else ('throw_or_grapple' if any(t in n for t in ('slam','suplex','throw','driver','buster','plex')) else ('strike' if any(t in n for t in ('kick','punch','elbow','clothesline','lariat','uppercut')) else 'other')))))))
  w.writerow([i,name,p,family,'reference_script_name_only','not_mapped','deprecated_or_test_candidate' if 'bad' in n or 'test' in n else ''])
with (E/'retro_move_factory_runtime_script_directory.csv').open('w',newline='') as f:
 w=csv.writer(f);w.writerow(['script_id','script_name','source_offset','candidate_category','source_behavior_verified'])
 for i,p,name in scripts:
  cls='state_wrestler' if name.startswith('state_wrestler_') else ('combat_helper' if name.startswith('scr_') and any(s in name.lower() for s in ('pin','wrestler','ring','rope','cage','move','reversal')) else 'other')
  w.writerow([i,name,p,cls,'no'])
rep={'rooms':len(rooms),'arena_room_candidates':sum(x[2].startswith('rm_') and not any(s in x[2].lower() for s in ('menu','title','init','credits','cutscene','tournament','houseshow','gameover','postmatch','poundsofgold')) for x in rooms),'game_objects':len(objs),'script_resources':len(scripts),'named_wrestler_state_scripts':len(state),'state_name_lookup_not_code_disassembly':True}
(E/'CP482_RUNTIME_NAME_REPORT.json').write_text(json.dumps(rep,indent=2)+'\n')
print(rep)
