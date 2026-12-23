#!/usr/bin/env python3
import csv, tempfile, pathlib, subprocess
from cp497_build_donor_inventory import build
def check():
 with tempfile.TemporaryDirectory() as tmp:
  root=pathlib.Path(tmp);s=root/'sprites.csv';j=root/'join.csv';o=root/'out'
  with s.open('w',newline='') as f:
   w=csv.writer(f);w.writerow(['sprite_id','sprite_name','source_frames','source_sprite_speed','source_sprite_speed_type'])
   w.writerows([(0,'spr_AnimalSuplex',5,30,0),(1,'spr_warehouseArenaBackground',2,1,1),(2,'spr_chair',1,1,1)])
  with j.open('w',newline='') as f:
   w=csv.writer(f);w.writerow(['actor_id','sprite_id','indexed_frames','authored_frames','missing_ordinals','timing_status'])
   w.writerow([0,0,5,5,0,0])
  a=build(s,j,o)
  assert a['original_sprt_resources']==3
  assert a['native_indexed_unique_sprites']==1
  assert a['nonwrestler_unassigned_sprite_resources']==2
  assert a['arena_layouts_assembled']==0 and a['gameplay_moves_authenticated']==0
  rows=list(csv.DictReader((o/'CP497_all_source_sprite_inventory.csv').open()))
  assert rows[0]['move_name_candidates']=='suplex'
  assert rows[1]['discovery_tags']=='arena_or_stage;crowd_and_scenery'
  verifier=str(pathlib.Path(__file__).with_name('cp497_verify_inventory'))
  cmd=[verifier,str(o/'CP497_all_source_sprite_inventory.csv'),'3']
  assert subprocess.run(cmd,capture_output=True).returncode==0
  assert subprocess.run(cmd[:-1]+['4'],capture_output=True).returncode!=0
  m=o/'CP497_all_source_sprite_inventory.csv';orig=m.read_text()
  m.write_text(orig.replace('SPRT_header+native_index,false','SPRT_header+native_index,true',1))
  assert subprocess.run(cmd,capture_output=True).returncode!=0
  m.write_text(orig)
  j.write_text(j.read_text()+'0,0,5,5,0,0\n')
  try:build(s,j,o)
  except ValueError:pass
  else:raise AssertionError('duplicate actor link accepted')
  j.write_text(j.read_text().rsplit('0,0,5,5,0,0\n',1)[0])
  j.write_text(j.read_text().replace('0,0,5,5,0,0','0,0,4,5,0,0'))
  try:build(s,j,o)
  except ValueError:pass
  else:raise AssertionError('unverified source frame mapping accepted')
  s.write_text(s.read_text()+'2,spr_duplicate,1,1,1\n')
  try:build(s,j,o)
  except ValueError:pass
  else:raise AssertionError('duplicate sprite accepted')
 print('CP497_TEST_PASS synthetic candidate evidence gates and manifest tamper checks')
if __name__=='__main__':check()
