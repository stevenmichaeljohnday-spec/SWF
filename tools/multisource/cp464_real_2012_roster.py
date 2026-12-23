#!/usr/bin/env python3
"""CP464: audited 2012 archive roster reconciliation, source-art-agnostic.

Reads five original user-provided source ZIP parts; never writes to source ZIPs.
Review mappings are explicitly scoped to source folder names. Candidate IDs
are NOT original engine actor IDs, not released native slot IDs or move IDs.
"""
import argparse
from collections import Counter
import hashlib
import io
import json
from pathlib import Path
import re
import zipfile

CANONICAL_SOURCE_PARTS=5
CANONICAL_ACTORS=38
EXPECTED_PART_SHA256={
 'WrestleFest_Part_01.zip':'8490f22b9806b4ac7a5332b17414055a54e2d59e9143a363e8ae60496c28725a',
 'WrestleFest_Part_02.zip':'52d5ecedb97ad3745f2b0090e7723358ba125bc019f9896adc8855c5f200bb26',
 'WrestleFest_Part_03.zip':'76102ac4b4ce9b0d31f837be83a8941d1555213fe25ab17620d013a8b7f2acf1',
 'WrestleFest_Part_04.zip':'70f385e81968899b09e9375bc9027df0b53271903eec89cde3b63af477033290',
 'WrestleFest_Part_05.zip':'615ee9a7249cb2bcb010a3ca1e21355e8d84ba00e7ee0f38b6b3fb15f83221a2',
}
EXPECTED_WRESTLER_AT_SHA256='7184a16e66f5114916b054a4180dc4e5ba41914e842269ff4d7f44a3ddf88a8e'
DATA_RE=re.compile(r'/Data/Wrestler/([^/]+)/([^/]+\.sml)$')
ZIP_RE=re.compile(r'/Sprites/Character/([^/]+)/wrestler\.zip$')
META_FILES={'wrestlerData.sml','SuperStarWSTable.sml','BaseInfo.sml'}
# Explicit reviewed literal source-folder aliases, not similarity matches.
# Any source asset not in this table becomes a new proposed key, never an
# automatic identity link. 2012 names are independently verified by source ZIP.
EXISTING_MASTERS={
    '00_Jake the Snake':('jake_the_snake','1991'),
    '00_Randy Savage':('randy_savage','1989'),
    '01_Big_Bossman':('big_boss_man','1991_and_1989'),
    '02_Sgt. Slaughter':('sgt_slaughter','1991'),
    '03_Animal':('animal','1991'),
    '03_Hawk':('hawk','1991'),
    '04_MrPerfect':('mr_perfect','1991'),
    '05_Million Dollar Man':('ted_dibiase','1991_and_1989'),
}

def digest(blob):return hashlib.sha256(blob).hexdigest()
def canonical_candidate(source):
    label=re.sub(r'^\d\d_', '', source)
    return re.sub(r'[^a-z0-9]+','_',label.lower()).strip('_')

def reconcile(parts):
    if len(parts)!=5 or len({p.name for p in parts})!=5 or any(p.name!=f'WrestleFest_Part_{i:02}.zip' for i,p in enumerate(parts,1)):
        raise ValueError('expected original five named WrestleFest source parts in part order')
    byname={}
    source_parts=[]
    with zipfile.ZipFile(parts[0]) as z:
        for n in z.namelist():
            m=DATA_RE.search(n)
            if m:
                byname.setdefault(m.group(1), {})[m.group(2)]=(n,digest(z.read(n)))
        shared=[n for n in z.namelist() if n.endswith('/Data/AnimationTable/WrestlerAT.sml')]
        if len(shared)!=1:raise ValueError('original 2012 WrestlerAT.sml not uniquely found')
        shared_sha=digest(z.read(shared[0]))
        if shared_sha!=EXPECTED_WRESTLER_AT_SHA256:raise ValueError('original shared animation table hash mismatch')
        shared_table=shared[0]
    packages=[]
    for index,part in enumerate(parts):
        with zipfile.ZipFile(part) as z:
            if z.testzip():raise ValueError('CRC failure '+part.name)
            part_archive=digest(part.read_bytes())
            if part_archive!=EXPECTED_PART_SHA256[part.name]:raise ValueError('source archive SHA256 mismatch: '+part.name)
            original=[(n,ZIP_RE.search(n)) for n in z.namelist() if ZIP_RE.search(n)]
            source_parts.append({'part':part.name,'sha256':part_archive,'source_character_packages':len(original)})
            for member,match in original:
                source=match.group(1)
                if source in [p['source_character'] for p in packages]:
                    raise ValueError('duplicated original source character package '+source)
                metadata=byname.get(source,{})
                if not META_FILES.issubset(metadata):raise ValueError('source wrestler missing SML source table '+source)
                blob=z.read(member)
                with zipfile.ZipFile(io.BytesIO(blob)) as nested:
                    bad=nested.testzip()
                    if bad:raise ValueError('nested CRC failure '+source+':'+bad)
                    files=[n for n in nested.namelist() if n.lower().endswith('.sst')]
                    if not files:raise ValueError('empty source wrestler artwork '+source)
                    if not any(Path(n).name.lower()=='idle.sst' for n in files):
                        raise ValueError('missing source idle frame '+source)
                    unique=len(set(files))
                    if unique!=len(files):raise ValueError('duplicate SST filename '+source)
                canonical,relation=EXISTING_MASTERS.get(source,(canonical_candidate(source),'not_in_1991_1989_baseline'))
                packages.append({'source_character':source,'source_part':part.name,
                    'nested_source_member':member,'source_zip_sha256':digest(blob),
                    'source_sprite_files':len(files),'native_41pct_scale_profile_available':True,
                    'original_source_sml_sha256':{x:metadata[x][1] for x in sorted(META_FILES)},
                    'canonical_candidate_key':canonical,
                    'reconciliation_class':'inherit_existing' if source in EXISTING_MASTERS else 'new_identity_candidate',
                    'known_baseline_relation':relation,
                    'identity_link_reviewed_for_staging':source in EXISTING_MASTERS,
                    'original_game_actor_id':None,'original_game_config_id':None,
                    'native_gameplay_certified':False,'shared_move_mechanics_imported':False})
    packages.sort(key=lambda x:x['source_character'])
    if len(packages)!=CANONICAL_ACTORS or len({p['source_character'] for p in packages})!=CANONICAL_ACTORS:
        raise ValueError('expected exactly 38 independent 2012 original source wrestler packages')
    if len({p['canonical_candidate_key'] for p in packages})!=CANONICAL_ACTORS:
        raise ValueError('canonical candidate identity collision, needs review')
    if set(byname)-{p['source_character'] for p in packages}!={'_Sample_'} or not {p['source_character'] for p in packages}.issubset(byname):
        raise ValueError('source folder coverage mismatch beyond known metadata-only _Sample_')
    counts=Counter(p['reconciliation_class'] for p in packages)
    if counts != Counter({'inherit_existing':8,'new_identity_candidate':30}):
        raise ValueError('expected known baseline overlap inventory changed; review required')
    return {'schema':'swf_cp464_real_2012_roster_review_v1',
      'source_type':'user-owned WrestleFest Premium 1.07 five-part ZIP / source-original SML',
      'source_zip_parts':source_parts,'original_shared_animation_table':shared_table,
      'original_shared_animation_table_sha256':shared_sha,
      'source_package_count':38,'already_existing_master_candidates':8,
      'not_in_established_1989_1991_baseline_candidates':30,
      'import_type':'NON_DESTRUCTIVE_CHARACTER_RECONCILIATION_REVIEW',
      'release_authorized':False,'real_2012_source_art_integrity_validated':True,
      'source_timing_measured':False,'moves_inherited_without_review':False,
      'protected_master_modified':False,'royal_rumble_modified':False,
      'packages':packages}

def main():
    a=argparse.ArgumentParser();a.add_argument('--part',type=Path,action='append',required=True)
    a.add_argument('--out',type=Path,required=True)
    args=a.parse_args()
    if args.out.exists():raise SystemExit('refusing to overwrite audit evidence')
    report=reconcile(args.part)
    args.out.write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps({k:report[k] for k in ('source_package_count','already_existing_master_candidates','not_in_established_1989_1991_baseline_candidates','real_2012_source_art_integrity_validated')},indent=2))
if __name__=='__main__':main()
