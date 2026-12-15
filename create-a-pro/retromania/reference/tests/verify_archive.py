#!/usr/bin/env python3
"""Standalone exact-content and import-index check on the CP510 private archive."""
import sys,zipfile,hashlib,json,csv,io,collections
from pathlib import Path
p=Path(sys.argv[1]);prefix='CP510/WrestlerFactory/ReferenceLibraries/RetroMania/'
with zipfile.ZipFile(p) as z:
 names=set(z.namelist());assert z.testzip() is None
 manifest=json.loads(z.read('CP510/PROVENANCE_AND_INTEGRITY_MANIFEST.json'))
 assert manifest['reference_only'] is True and manifest['no_gameplay_or_protected_master_changes'] is True
 assert manifest['original_sprite_sheets']==846 and manifest['approved_animation_sheets']==846
 assert manifest['actors_approved']==25 and manifest['source_clip_lane_records']==1692
 hashes=0;totalbytes=0
 for f in manifest['files']:
  data=z.read(prefix+f['path']);assert hashlib.sha256(data).hexdigest()==f['sha256'],f['path']
  assert len(data)==f['size'],f['path']
  totalbytes+=len(data);hashes+=1
 assert hashes==1770
 imported=json.loads(z.read(prefix+'Metadata/retro_wrestler_factory_import_index.json'))
 assert len(imported['clips'])==846
 for clip in imported['clips']:
  assert prefix+clip['original_source_sheet'] in names
  assert prefix+clip['approved_geometry_sheet'] in names
  assert len(clip['lane_records'])==2 and clip['role_authentication']=='source_names_only_NOT_verified'
 actors=json.loads(z.read(prefix+'Metadata/retro_approved_actor_registry.json'))
 assert len(actors)==25
 assert all(prefix+a['standing_png'] in names and a['approval_locked'] for a in actors)
 original=list(csv.DictReader(io.StringIO(z.read(prefix+'Metadata/OriginalSourceCatalogues/retro_move_factory_source_sequences.csv').decode())))
 crosswalk=list(csv.DictReader(io.StringIO(z.read(prefix+'Metadata/OriginalSourceCatalogues/CP481_source_frame_crosswalk.csv').decode())))
 rates=list(csv.DictReader(io.StringIO(z.read(prefix+'Metadata/OriginalSourceCatalogues/CP488_all_18893_original_sprite_speeds.csv').decode())))
 assert len(rates)==18893,len(rates)
 print('SWF510_COMPLETE_PRIVATE_LIBRARY_HASH_PASS',hashes,'files',totalbytes,'source bytes')
 print('SWF510_ORIGINAL_SOURCE_CATALOGUES',len(original),'source sequence records',len(crosswalk),'source frame crosswalk rows',len(rates),'source speed records')
 assert len(crosswalk)==145457,(len(crosswalk))
 print('SWF510_RESTORED_SOURCE_REFERENCE_PASS',len(imported['clips']),'approved source-linked clips',len(actors),'actors')
