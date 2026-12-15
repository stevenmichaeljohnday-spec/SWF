#!/usr/bin/env python3
"""Clean-room metadata contract: no private source art required."""
import pathlib,sys,json
root=pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'src'))
from resolve_reference import RetroReferenceLibrary

if len(sys.argv)>1:index=pathlib.Path(sys.argv[1]);base=index.parent
else:index=root/'metadata'/'retro_wrestler_factory_import_index.json';base=index.parent
payload=json.loads(index.read_text())
assert payload['reference_only'] is True
clips=payload['clips'];assert len(clips)==846
assert len({(x['actor_group'],x['move_source_stem']) for x in clips})==846
assert len({x['actor_group'] for x in clips})==25
for x in clips:
 assert x['role_authentication']=='source_names_only_NOT_verified'
 assert x['effective_runtime_timing']=='unknown'
 assert len(x['lane_records'])==2
 for lane in x['lane_records']:
  assert lane['runtime_role']=='UNVERIFIED' and lane['effective_runtime_speed']=='UNVERIFIED'
  assert lane['source_frame_count']>=1 and lane['authored_source_speed']>=0
print('SWF510_METADATA_CONTRACT_PASS',len(clips),'source candidate sheets',len(clips)*2,'original lanes')
