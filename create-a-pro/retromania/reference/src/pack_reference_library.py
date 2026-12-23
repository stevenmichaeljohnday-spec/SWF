#!/usr/bin/env python3
"""CP510 final packaging: immutable CP505/506/508 original/approved artwork
and CP498/499/509 source metadata. No render or sprite regeneration.
"""
import argparse,csv,hashlib,io,json,zipfile
from pathlib import Path

BASE='CP510/WrestlerFactory/ReferenceLibraries/RetroMania/'

def digest(p):
 h=hashlib.sha256()
 with open(p,'rb') as f:
  for block in iter(lambda:f.read(4*1024*1024),b''):h.update(block)
 return h.hexdigest()

def run(a):
 archives={x:zipfile.ZipFile(getattr(a,x)) for x in ['cp505','cp506','cp508','cp498','cp499','cp502']}
 expected={x:digest(getattr(a,x)) for x in archives}
 files=[];counts={}
 def add(target,z,source,dest,kind):
  content=z.read(source)
  arc=BASE+dest
  compression=zipfile.ZIP_STORED if arc.endswith('.png') or arc.endswith('.swf505') else zipfile.ZIP_DEFLATED
  target.writestr(arc,content,compress_type=compression,compresslevel=5 if compression==zipfile.ZIP_DEFLATED else None)
  files.append({'path':dest,'size':len(content),'sha256':hashlib.sha256(content).hexdigest(),'source':kind})
  counts[kind]=counts.get(kind,0)+1
 output=Path(a.output);output.parent.mkdir(parents=True,exist_ok=True)
 with zipfile.ZipFile(output,'w',allowZip64=True) as target:
  src=archives['cp506'];dst=archives['cp508'];cp505=archives['cp505'];cp498=archives['cp498'];cp499=archives['cp499'];cp502=archives['cp502']
  sources=sorted(n for n in src.namelist() if n.startswith('CP506/assets/all_original_sprite_sheets/') and n.endswith('.png'))
  treated=sorted(n for n in dst.namelist() if n.startswith('CP508/assets/approved_physical_geometry_source_order/') and n.endswith('.png'))
  standing=sorted(n for n in dst.namelist() if n.startswith('CP508/assets/approved_standing_sprites/') and n.endswith('.png'))
  scenes=sorted(n for n in cp499.namelist() if n.startswith('CP499/native/scenes/') and n.endswith('.swf499'))
  scene_specs=sorted(n for n in cp499.namelist() if n.startswith('CP499/native/scenes/') and n.endswith('.json'))
  previews=sorted(n for n in cp499.namelist() if n.startswith('CP499/previews/') and n.endswith('_frame0_source_composite_PROVISIONAL.png'))
  assert len(sources)==846 and len(treated)==846 and len(standing)==25 and len(scenes)==8 and len(scene_specs)==8 and len(previews)==8
  assert {Path(n).name for n in sources}=={Path(n).name for n in treated}
  for i,n in enumerate(sources):add(target,src,n,n.replace('CP506/assets/all_original_sprite_sheets/','Original/SpriteSheets/'),'unmodified_original_sheet')
  for n in treated:add(target,dst,n,n.replace('CP508/assets/approved_physical_geometry_source_order/','Approved/AnimationSheets/'),'approved_physical_geometry_sheet')
  for n in standing:add(target,dst,n,n.replace('CP508/assets/approved_standing_sprites/','Approved/Standing/'),'unchanged_user_approved_standing')
  add(target,cp505,'CP505/outputs/swf505_recovered_animation_bank.swf505','Original/NativeBank/CP505_original_frame_bank.swf505','original_native_bank')
  add(target,cp505,'CP505/outputs/swf505_source_clip_manifest.json','Metadata/CP505_source_clip_manifest.json','source_metadata')
  add(target,src,'CP506/assets/source_name_index.json','Metadata/CP506_source_name_index.json','source_metadata')
  add(target,dst,'CP508/assets/approved_25_geometry.csv','Metadata/approved_25_geometry.csv','approved_geometry_provenance')
  add(target,dst,'CP508/assets/approved_physical_geometry_source_order/approved_geometry_source_order_manifest.json','Metadata/CP508_approved_animation_frame_manifest.json','source_metadata')
  add(target,dst,'CP508/assets/approved_standing_sprites_manifest.json','Metadata/CP508_approved_standing_manifest.json','approved_geometry_provenance')
  for n in scenes:add(target,cp499,n,n.replace('CP499/native/scenes/','Environments/ScenePackets/'),'source_static_scene_packet')
  for n in scene_specs:add(target,cp499,n,n.replace('CP499/native/scenes/','Environments/ScenePackets/'),'source_static_scene_manifest')
  for n in previews:add(target,cp499,n,n.replace('CP499/previews/','Environments/StaticPreviews/'),'provisional_scene_reference_preview')
  for n in sorted(n for n in cp498.namelist() if n.startswith('CP498/') and (n.endswith('.csv') or n.endswith('_verification.json') or n.endswith('_certificate.json'))):
   add(target,cp498,n,n.replace('CP498/','Environments/LayerRegistry/'),'source_static_scene_metadata')
  for n in ['CP502/source/CP481_source_frame_crosswalk.csv','CP502/source/retro_move_factory_source_sequences.csv','CP502/outputs/role_counterpart_candidates.csv']:
   add(target,cp502,n,n.replace('CP502/source/','Metadata/OriginalSourceCatalogues/').replace('CP502/outputs/','Metadata/OriginalSourceCatalogues/'),'full_source_animation_metadata')
  cp509root=Path(a.cp509root)
  for path in sorted((cp509root/'outputs').glob('*')):
   content=path.read_bytes();arc=BASE+'Metadata/'+path.name
   target.writestr(arc,content,compress_type=zipfile.ZIP_DEFLATED)
   files.append({'path':'Metadata/'+path.name,'size':len(content),'sha256':hashlib.sha256(content).hexdigest(),'source':'original_authored_sprite_rates'})
   counts['original_authored_sprite_rates']=counts.get('original_authored_sprite_rates',0)+1
  for srcname,dstname in [('CP488_all_18893_original_sprite_speeds.csv','Metadata/OriginalSourceCatalogues/CP488_all_18893_original_sprite_speeds.csv')]:
   addlocal=cp509root/'metadata'/srcname
   content=addlocal.read_bytes();target.writestr(BASE+dstname,content,compress_type=zipfile.ZIP_DEFLATED)
   files.append({'path':dstname,'size':len(content),'sha256':hashlib.sha256(content).hexdigest(),'source':'complete_source_authored_rate_catalogue'})
   counts['complete_source_authored_rate_catalogue']=1
  closure=Path(a.closureroot)
  for path in ['metadata/retro_wrestler_factory_import_index.json','metadata/retro_approved_actor_registry.json','metadata/reference_integrity_report.json']:
   content=(closure/path).read_bytes();dest='Metadata/'+Path(path).name
   target.writestr(BASE+dest,content,compress_type=zipfile.ZIP_DEFLATED)
   files.append({'path':dest,'size':len(content),'sha256':hashlib.sha256(content).hexdigest(),'source':'wrestler_factory_import_contract'})
   counts['wrestler_factory_import_contract']=counts.get('wrestler_factory_import_contract',0)+1
  for path in ['START_HERE.md','src/resolve_reference.py','tests/test_reference_resolver.py','src/build_reference_index.py','src/pack_reference_library.py','tests/verify_archive.py','tests/test_metadata_contract.py']:
   content=(closure/path).read_bytes();target.writestr('CP510/'+path,content,compress_type=zipfile.ZIP_DEFLATED)
  original_game_master_deps={'source_master_cp482_location':'https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q',
   'original_data_win_source_sha256':'f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10',
   'original_full_15944_sprite_bank':'external_CP482_master_dependency_not_duplicated',
   'original_145457_row_18893_sprite_frame_crosswalk':'Metadata/OriginalSourceCatalogues/CP481_source_frame_crosswalk.csv',
   'original_all_15944_sprite_sequence_catalogue':'Metadata/OriginalSourceCatalogues/retro_move_factory_source_sequences.csv',
   'native_cp505_bank_scope':'only_846_source_name_animation_candidates',
   'still_unverified':'source role pairing, runtime image_speed overrides, live actor synchronization, live arena draw order'}
  ledger={'title':'SWF CP510 RetroMania donor reference closure','status':'REFERENCE_LIBRARY_CLOSED_WITH_RUNTIME_UNKNOWNS',
   'reference_only':True,'actors_approved':25,'original_sprite_sheets':846,'approved_animation_sheets':846,
   'source_clip_lane_records':1692,'source_animation_sheets_by_source_name_only':True,
   'source_authenticated_speed_records_all':18893,'source_catalogue_original_indexed_sequences':15944,
   'source_catalogue_original_wrestler_indexed_frames_cp489':128439,'source_full_cp481_sprite_frame_crosswalk_rows':145457,'static_original_environment_scene_packets':8,
   'approved_26_japanese_donors':'separate_closed_workstream_not_reembedded',
   'source_archive_sha256':expected,'component_counts':counts,'source_master_dependencies':original_game_master_deps,
   'files':files,'no_gameplay_or_protected_master_changes':True}
  target.writestr('CP510/PROVENANCE_AND_INTEGRITY_MANIFEST.json',json.dumps(ledger,indent=2)+'\n',compress_type=zipfile.ZIP_DEFLATED)
  target.writestr('CP510/COMPONENT_SHA256SUMS.txt','\n'.join(f"{x['sha256']}  {x['path']}" for x in files)+'\n',compress_type=zipfile.ZIP_DEFLATED)
 print('SWF510_PACKAGED_REFERENCE_LIBRARY',len(files),'items',counts,'archive_bytes',output.stat().st_size)
 return ledger
if __name__=='__main__':
 parser=argparse.ArgumentParser()
 for key in ['cp505','cp506','cp508','cp498','cp499','cp502','cp509root','closureroot','output']:parser.add_argument('--'+key,required=True)
 args=parser.parse_args();run(args)
