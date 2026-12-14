#!/usr/bin/env python3
"""Read-only CP482 donor intake: exact archive references, no conjectural timing.
This file contains NO donor artwork. Source archives remain private.
"""
import csv, hashlib, json, re, struct, zipfile
from collections import defaultdict, Counter
from pathlib import Path
BASE=Path(__file__).resolve().parents[1]
ROOT=BASE.parent
E=BASE/'evidence';P=BASE/'private'
for p in (E,P):p.mkdir(parents=True,exist_ok=True)
S=ROOT/'swf_cp481'/'evidence'
SRC_DATA=(P/'data.win') if (P/'data.win').exists() else (ROOT/'retromania_recovered'/'data.win')
assert SRC_DATA.stat().st_size==73641532
source_sha=hashlib.sha256(SRC_DATA.read_bytes()).hexdigest()
assert source_sha=='f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10'
manifest_path=(P/'RetroMania_manifest.json') if (P/'RetroMania_manifest.json').exists() else (ROOT/'RetroMania_manifest.json')
manifest=json.loads(manifest_path.read_text())
want={x['name'].rsplit('/',1)[-1]:x for x in manifest if x['name'].lower().endswith('.yytex')}
assert len(want)==98
parts={};checksums={}
# When the original donor sources are in this private checkpoint, verify their
# actual bytes directly; otherwise recover from the eleven user-provided ZIPs.
provenance={}
prior=E/'retro_texture_atlas_bank.csv'
if prior.exists():
 for r in csv.DictReader(prior.open()):
  if r['original_file']:provenance[r['original_file']]=int(r['original_part'])
if all((P/name).is_file() for name in want):
 for name,entry in want.items():
  raw=(P/name).read_bytes();assert len(raw)==entry['size'] and raw[:4]==b'2zoq'
  width,height=struct.unpack_from('<HH',raw,4)
  assert 0<width<=4096 and 0<height<=4096
  digest=hashlib.sha256(raw).hexdigest()
  if prior.exists():
   x=next((x for x in csv.DictReader(prior.open()) if x['original_file']==name),None)
   assert x and x['sha256']==digest
  checksums[name]={'source_part':provenance.get(name,''),'byte_length':len(raw),'sha256':digest,'width':width,'height':height}
  parts[name]=provenance.get(name,'')
else:
 for num in range(1,10):
  archive=ROOT/f'RetroMania_Part_{num:03}.zip'
  with zipfile.ZipFile(archive) as z:
   for f in z.infolist():
    name=f.filename.rsplit('/',1)[-1]
    if name not in want:continue
    if name in parts:raise ValueError('duplicate asset '+name)
    raw=z.read(f)  # zipfile checks CRC for this entry
    assert len(raw)==want[name]['size'] and raw[:4]==b'2zoq'
    width,height=struct.unpack_from('<HH',raw,4)
    assert 0<width<=4096 and 0<height<=4096
    checksums[name]={'source_part':num,'byte_length':len(raw),'sha256':hashlib.sha256(raw).hexdigest(),'width':width,'height':height}
    (P/name).write_bytes(raw)
    parts[name]=num
assert set(parts)==set(want),(len(parts),len(want),sorted(set(want)-set(parts)))
# Exact texture group assignment and local texture ordinal, from actual data.win TGIN.
b=SRC_DATA.read_bytes();u=lambda off:struct.unpack_from('<I',b,off)[0]
chunks={};at=8
while at+8<=len(b):
 tag=b[at:at+4].decode('ascii'); n=u(at+4); assert at+8+n<=len(b)
 chunks[tag]=(at+8,n);at+=n+8
assert at==len(b)
tg=chunks['TGIN'][0];ng=u(tg+4);lookup={};group_textures={}
strg=chunks['STRG'][0]
for i in range(ng):
 q=u(tg+8+i*4);count=u(q+36)
 label=b[u(q):].split(b'\x00',1)[0].decode('ascii')
 refs=[u(q+40+4*j) for j in range(count)]
 group_textures[label]=refs
 for j,tex in enumerate(refs):
  assert tex not in lookup
  lookup[tex]=(label,j)
assert len(lookup)==107
# Classification of source assets; not an assertion about SWF roster membership.
WRESTLERS={
 'animal_sprites','austin_idol','ax','bigstevie','blue_meanie','brian_meyers','chris_bey',
 'colt_cabana','hawk_sprites','hollywood_nova','jamesstorm','jeff_cobb','johnnyretro',
 'machoman','magnum','matt_cordona','mhughes','nick_aldis','nikita_koloff',
 'rickymorton','robertgibson','smash','tommy_dreamer','war_horse','zacksabre',
}
UNIVERSE={'story','storyendinggifs','postcredits','attractmode','introandemblems','houseshow_gifs','menus','poundsofgold','wrestlerpals'}
TEST={'test_wrestler_sprites','__yy__0spr_dynamic_fallback_yyg_auto_gen_tex_group_name_0','__yy__1fallbacktexture.png_yyg_auto_gen_tex_group_name_'}
INTERNAL={'default','all_ring_assets'}
def category(g):
 if g in WRESTLERS:return 'wrestler'
 if g in UNIVERSE:return 'universe_deferred'
 if g in TEST:return 'test_internal'
 if g in INTERNAL:return 'engine_internal'
 return 'arena_environment'
with (E/'retro_texture_atlas_bank.csv').open('w',newline='') as h:
 w=csv.writer(h);w.writerow(['texture_id','group_name','atlas_ordinal','asset_class','original_file','original_part','available_external','width','height','compressed_bytes','sha256','review_status'])
 for tex in range(107):
  group,ord=lookup[tex];file=f'{group}_{ord}.yytex';meta=checksums.get(file)
  w.writerow([tex,group,ord,category(group),file if meta else '',meta['source_part'] if meta else '',bool(meta),meta['width'] if meta else '',meta['height'] if meta else '',meta['byte_length'] if meta else '',meta['sha256'] if meta else '', 'source_verified' if meta else 'non_external_resource'])
# Every frame mapped, source-aligned, with no assumed event duration.
files_by_texture={t:(g,j) for t,(g,j) in lookup.items()}
source_frames=(S/'retromania_all_frames.csv') if (S/'retromania_all_frames.csv').exists() else (E/'CP481_source_frame_crosswalk.csv')
allrows=list(csv.DictReader(source_frames.open()))
assert len(allrows)==145457
# Validate every external mapped crop against the YYTEX header bounds.
validated=Counter();missing=Counter();fails=[]
for row in allrows:
 tex=int(row['texture_id']);g,ord=lookup[tex]
 assert g==row['group_name']
 f=f'{g}_{ord}.yytex';m=checksums.get(f)
 if not m:
  missing[g]+=1;continue
 x,y,w,h=map(int,(row['source_x'],row['source_y'],row['source_w'],row['source_h']))
 if x<0 or y<0 or not w or not h or x+w>m['width'] or y+h>m['height']:
  fails.append((row['sprite_name'],row['ordinal'],f,x,y,w,h,m['width'],m['height']))
 validated[g]+=1
assert not fails,repr(fails[:5])
source_sprites=(S/'retromania_sprite_definitions.csv') if (S/'retromania_sprite_definitions.csv').exists() else (E/'CP481_source_sprite_definitions.csv')
SPR=list(csv.DictReader(source_sprites.open()))
assert len(SPR)==18893
# Each source SPRT definition has a stable record. Scaling is NOT approved from lexical evidence.
with (E/'retro_wrestler_factory_index.csv').open('w',newline='') as h:
 w=csv.writer(h);w.writerow(['source_sprite_id','source_name','character_group','animation_family_hint','frame_count','source_canvas_w','source_canvas_h','conversion_status','native_event_status','source_art_status'])
 for row in SPR:
  if row['texture_group'] not in WRESTLERS:continue
  w.writerow([row['sprite_id'],row['sprite_name'],row['texture_group'],row['animation_family'],row['frame_count'],row['canvas_w'],row['canvas_h'],'awaiting_retromania_art_treatment','unmapped','source_frame_geometry_verified'])
# Move bank is an additive donor reference, with source-specific event and paired playback unknown.
with (E/'retro_move_factory_source_sequences.csv').open('w',newline='') as h:
 w=csv.writer(h);w.writerow(['source_sprite_id','source_sprite_name','original_actor_group','family_hint','source_frames','role_hint','paired_sequence_status','native_event_status','timing_status','capture_status'])
 for row in SPR:
  if row['texture_group'] not in WRESTLERS:continue
  nm=row['sprite_name']; lo=nm.lower()
  role='possible_incoming' if re.search(r'in(?:pin|slam|suplex|kick|punch|throw|grapple|submission|whip|attack|reversal)',lo) else ('possible_attacker' if re.search(r'perform|out(?:pin|slam|suplex|kick|punch|throw|grapple)',lo) else 'not_inferred')
  w.writerow([row['sprite_id'],nm,row['texture_group'],row['animation_family'],row['frame_count'],role,'not_verified','unmapped','not_verified','reference_only'])
# Source-native numeric move properties are not installed as SWF gameplay parameters.
source_moves=(S/'retromania_move_properties_reference.csv') if (S/'retromania_move_properties_reference.csv').exists() else (E/'CP481_source_move_properties.csv')
move_rows=list(csv.DictReader(source_moves.open()))
with (E/'retro_move_factory_categories.csv').open('w',newline='') as h:
 w=csv.writer(h);w.writerow(['source_move_category','profile_row_count','unique_value_profiles','status'])
 group=defaultdict(list)
 for r in move_rows:group[r['move_category']].append(r)
 for key,rs in sorted(group.items()):
  val={(x['damage'],x['momentum_gain'],x['momentum_damage'],x['other_properties']) for x in rs}
  w.writerow([key,len(rs),len(val),'raw_donor_reference_not_SWF_balancing'])
# Arena library: preserves exact source sprite names, not fabricated scenes.
with (E/'retro_arena_library.csv').open('w',newline='') as h:
 w=csv.writer(h);w.writerow(['group_name','source_sprite_count','source_frames','external_texture_pages','source_sprite_sample','environment_layers_status','collision_status','visual_treatment'])
 group=defaultdict(list)
 for row in SPR:
  if category(row['texture_group'])=='arena_environment':group[row['texture_group']].append(row)
 for name,rs in sorted(group.items()):
  files=sum(f'{name}_{i}.yytex' in checksums for i in range(len(group_textures[name])))
  w.writerow([name,len(rs),sum(int(x['frame_count']) for x in rs),files,'; '.join(x['sprite_name'] for x in rs[:5]),'not_reconstructed','not_verified','source_reference_only'])
with (E/'retro_universe_deferred_index.csv').open('w',newline='') as h:
 w=csv.writer(h);w.writerow(['group_name','source_sprite_count','source_frames','original_texture_pages','review_status'])
 group=defaultdict(list)
 for row in SPR:
  if row['texture_group'] in UNIVERSE:group[row['texture_group']].append(row)
 for name,rs in sorted(group.items()):
  w.writerow([name,len(rs),sum(int(x['frame_count']) for x in rs),sum(f'{name}_{i}.yytex' in checksums for i in range(len(group_textures[name]))),'banked_not_extracted_or_integrated'])
# Explicit structure for all detected wrestlers, no manufactured physical proportions.
with (E/'retro_wrestler_groups.csv').open('w',newline='') as h:
 w=csv.writer(h);w.writerow(['character_group','source_sprite_sequences','source_frames','original_atlas_files','original_archive_parts','approved_target_geometry','art_treatment'])
 for group in sorted(WRESTLERS):
  rs=[r for r in SPR if r['texture_group']==group]
  files=[f'{group}_{i}.yytex' for i in range(len(group_textures[group]))]
  assert all(n in checksums for n in files)
  w.writerow([group,len(rs),sum(int(x['frame_count']) for x in rs),';'.join(files),';'.join(str(checksums[n]['source_part']) for n in files),'pending_per_character','RetroMania_treatment_unapproved'])
report={
 'source_sha256':source_sha,'source_file_bytes':SRC_DATA.stat().st_size,
 'part_archives_located':9,'external_texture_pages_recovered':len(checksums),
 'external_texture_pages_bytes':sum(x['byte_length'] for x in checksums.values()),
 'game_txtr_records':len(lookup),'non_external_txtr_records':len(lookup)-len(checksums),
 'frame_crop_references_validated_against_external_atlas_headers':sum(validated.values()),
 'frame_crop_references_internal_or_non_external':sum(missing.values()),
 'external_referenced_frames_by_class':{cat:sum(validated[g] for g in validated if category(g)==cat) for cat in ('wrestler','arena_environment','universe_deferred','test_internal','engine_internal')},
 'wrestler_groups':len(WRESTLERS),'wrestler_sprite_records':sum(x['texture_group'] in WRESTLERS for x in SPR),
 'wrestler_frame_records':sum(int(x['frame_count']) for x in SPR if x['texture_group'] in WRESTLERS),
 'move_source_sprite_candidates':sum(x['texture_group'] in WRESTLERS for x in SPR),
 'move_property_profile_rows':len(set(x['profile_index'] for x in move_rows)),
 'move_property_rows':len(move_rows),'move_category_names':len(set(x['move_category'] for x in move_rows)),
 'arena_groups':len(set(x['texture_group'] for x in SPR if category(x['texture_group'])=='arena_environment')),
 'universe_deferred_groups':len(set(x['texture_group'] for x in SPR if x['texture_group'] in UNIVERSE)),
 'internal_missing_external_frame_groups':dict(missing),
 'production_status':'asset intake, source indexing, original geometry and conversion API; not gameplay-integrated or art-approved',
 'protected_assets':'CP125 / CP380 / Royal Rumble / CP475 approval unchanged'
}
(E/'CP482_SOURCE_BANK_REPORT.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report,indent=2))
