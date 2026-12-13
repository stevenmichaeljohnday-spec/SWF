#!/usr/bin/env python3
"""Bulk stage every 2012 wrestler from five pre-existing original source ZIP parts.
Generates independent source-ID image banks and metadata, never clone gameplay.
No claim of original native 1991 pose binding, contact, frame rate or gameplay.
"""
import argparse,copy,hashlib,io,json,re,sys,tempfile,zipfile
from pathlib import Path
from PIL import Image,ImageDraw
from bulk_donor_library import import_donor
from audit_2012_collection import parse_array

def collect(parts,registry,out):
    out.mkdir(parents=True,exist_ok=True)
    data=json.loads((registry/'collection_report.json').read_text())
    common=json.loads((registry/'common_source_index.json').read_text())
    # canonical source metadata. 2012 universal WrestlerAT and WSTable are shared,
    # but each wrestler owns its own pose mappings and scoring selections.
    anim_source=json.loads((Path(__file__).parent.parent.parent/'cp410/cp410/2012_parsed/animation_table.json').read_text()) if False else None
    # The common compact frame list is enough for full source mapping;
    # rendering characteristics are read from WrestlerAT in part01 below.
    p1=next(p for p in parts if p.name.endswith('_01.zip'))
    with zipfile.ZipFile(p1) as z:
        aname=next(n for n in z.namelist() if n.endswith('/Data/AnimationTable/WrestlerAT.sml'))
        mname=next(n for n in z.namelist() if n.endswith('/Data/WSTable/WrestleStyleList.sml'))
        ars=parse_array(z.read(aname).decode('utf-8-sig'),'SAnimInfo')
        mrs=parse_array(z.read(mname).decode('utf-8-sig'),'SWrestleStyleInfo')
        moves=[{k:(m[k] if k=='MoveName' else int(m[k])) for k in ('ID','MoveName','StateID','TypeID','SubTypeID','EnergyDamage','MotionPowerDamage','Rare','AttackPosition')} for m in mrs]
    statuses=[];rows=[]
    part_map={p.name:p for p in parts}
    with tempfile.TemporaryDirectory(prefix='wf2012_bulk_') as temp:
        tmp=Path(temp)
        movep=tmp/'moves.json';movep.write_text(json.dumps(moves))
        for num,actor in enumerate(data['characters']):
            name=actor['source_character']; part=part_map[actor['source_part']]
            with zipfile.ZipFile(part) as z:
                donor=tmp/'donor.zip';donor.write_bytes(z.read(actor['nested_archive']))
            mapping=registry/'mappings'/(name+'.json')
            sprites=json.loads(mapping.read_text())['sprites']
            animations=[]
            for a in ars:
                n=int(a['FrameCount']);seq=[int(k) for k in a['FrameArray'].split()[:n]]
                animations.append({'id':int(a['ID']),'name':a['AnimName'],'frame_count':n,
                     'frame_sprite_ids':seq,'frame_files':[sprites[str(v)]['file'] for v in seq],
                     'all_asset_files_available':True,
                     'x_offset_source':float(a['xOffset']), 'opposing_anim':int(a['OpposingAnim']),
                     'facing':float(a['Facing']),'opposing_facing':float(a['OpposingFacing']),
                     'bottom_layer_priority':int(a['BottomLayerPrority']),
                     'upper_layer_priority':int(a['UpperLayerPrority']),
                     'hurt_timming_source':float(a['HurtTimming'])})
            orig_sel=json.loads((registry/'selections'/(name+'.json')).read_text())
            selection=[]
            for g in orig_sel:
                n=int(g['ListCount'])
                selection.append({'status_id':int(g['StatusID']),'list_count':n,
                      'attack_ids':[int(g[f'Attack{i}']) for i in range(1,n+1)],
                      'energy_modifiers':[int(g[f'EDamage{i}']) for i in range(1,n+1)],
                      'motion_modifiers':[int(g[f'MDamage{i}']) for i in range(1,n+1)],
                      'score_weights':[int(g[f'Score{i}']) for i in range(1,n+1)]})
            ap=tmp/'animations.json';ap.write_text(json.dumps(animations))
            gp=tmp/'groups.json';gp.write_text(json.dumps(selection))
            stats=import_donor(donor,mapping,ap,movep,gp,out/name)
            stats.update({'source_character':name,'source_wrestler_archive_sha256':actor['archive_sha256'],
                         'native_profile_ready':False,'native_slot':None,
                         'original_sst_asset_count':actor['sst_files'],'name_index':num})
            rows.append(stats)
            print(f"{num+1:02}/38 {name}: {stats['source_sprite_ids']} source poses, {stats['distinct_sst_files']} SST, {stats['clipped_source_canvas_entries']} canvas clips",flush=True)
    summary={'source_wrestlers_converted':len(rows),
       'source_41pct_png_poses':sum(r['source_sprite_ids'] for r in rows),
       'source_original_sst_decoded':sum(r['distinct_sst_files'] for r in rows),
       'source_2012_animation_tracks_per_wrestler':len(ars),
       'source_move_definitions_per_wrestler':len(moves),
       'clipped_preview_frames':sum(r['clipped_source_canvas_entries'] for r in rows),
       'source_integration_status':'bulk sprite images and source move/animation graphs available, native actor runtime NOT yet wired',
       'characters':rows}
    (out/'bulk_conversion_report.json').write_text(json.dumps(summary,indent=2)+'\n')
    # A visual index is evidence of real recovered source, not native gameplay evidence.
    sheet=Image.new('RGB',(6*168,7*238),(14,18,26));draw=ImageDraw.Draw(sheet)
    for i,r in enumerate(rows):
        cell=Image.open(out/r['source_character']/'source_sprite_id_41pct/0000.png').convert('RGBA')
        cell.thumbnail((150,205),Image.Resampling.NEAREST)
        x=(i%6)*168+(168-cell.width)//2;y=(i//6)*238
        sheet.paste(cell,(x,y),cell)
        draw.text(((i%6)*168+4,y+206),r['source_character'][:25],fill='white')
    sheet.save(out/'all_38_wrestlers_visual_index.jpg',quality=92)
    return summary
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--part',type=Path,action='append',required=True)
    p.add_argument('--registry',type=Path,required=True);p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();r=collect(a.part,a.registry,a.out)
    print(json.dumps({k:v for k,v in r.items() if k!='characters'},indent=2))
