#!/usr/bin/env python3
import json,sys,tempfile
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'src'))
from resolve_reference import RetroReferenceLibrary

def test_with_reference_root(root):
 resolver=RetroReferenceLibrary(root)
 assert len(resolver._clips)==846
 for entry in resolver._clips.values():
  for lane in (0,1):
   result=resolver.find(entry['actor_group'],entry['move_source_stem'],lane,verify_files=True)
   assert result['source_animation_sheet'].is_file()
   assert result['approved_geometry_sheet'].is_file()
   assert not result['runtime_role_authenticated'] and not result['live_timing_authenticated']
   try:resolver.find(entry['actor_group'],entry['move_source_stem'],lane,require_effective_runtime_sync=True)
   except ValueError:pass
   else:raise AssertionError('accepted an unverified runtime synchronization')
 print('SWF510_FACTORY_REFERENCE_LOOKUP_PASS',len(resolver._clips),'clips',len(resolver._clips)*2,'original ordinal lanes')

if __name__=='__main__':
 if len(sys.argv)!=2:raise SystemExit('Usage: test_reference_resolver.py /path/to/RetroMania')
 test_with_reference_root(Path(sys.argv[1]))
