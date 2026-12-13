#!/usr/bin/env python3
"""Build a reproducible multi-wrestler 2012 registry from five local app-part ZIPs.
No assumption that a folder is a fully playable native wrestler.
"""
import argparse,hashlib,io,json,re,zipfile
from pathlib import Path

def parse_array(src,tag):
    match=re.search(r'<ARRAY\|'+re.escape(tag)+r'>\s+(\d+)',src)
    if not match:raise ValueError('missing '+tag)
    need=int(match.group(1));result=[];cur=None
    for line in src[match.end():].splitlines():
        s=line.strip()
        if s=='<ARRAYEND|'+tag+'>':break
        if s=='{':
            if cur is not None:raise ValueError('nested fields')
            cur={}
        elif s=='}':
            if cur is None:raise ValueError('unexpected closing brace')
            result.append(cur);cur=None
        elif cur is not None and s.startswith('<'):
            m=re.match(r'<([^|>]+)\|([^>]+)>\s*(.*)',s)
            if not m:raise ValueError('bad field '+s)
            typ,key,value=m.groups()
            if key in cur:raise ValueError('repeated field '+key)
            cur[key]=value.strip('"')
    if len(result)!=need:raise ValueError(f'{tag} expected {need}, found {len(result)}')
    return result

def discover(parts,out):
    out.mkdir(parents=True,exist_ok=True)
    row=[];archive_hashes=[]
    part1=next(p for p in parts if p.name.endswith('_01.zip'))
    with zipfile.ZipFile(part1) as z:
        # Direct source-side animation definitions. Each character's position table
        # resolves IDs to the specific pixels in their personal wrestler.zip.
        at=next(n for n in z.namelist() if n.endswith('/Data/AnimationTable/WrestlerAT.sml'))
        move=next(n for n in z.namelist() if n.endswith('/Data/WSTable/WrestleStyleList.sml'))
        animations=parse_array(z.read(at).decode('utf-8-sig'),'SAnimInfo')
        moves=parse_array(z.read(move).decode('utf-8-sig'),'SWrestleStyleInfo')
        common={'animation_count':len(animations),'move_count':len(moves),
                'animation_file_sha256':hashlib.sha256(z.read(at)).hexdigest(),
                'move_file_sha256':hashlib.sha256(z.read(move)).hexdigest()}
        (out/'common_source_index.json').write_text(json.dumps({'counts':common,
            'animation_index':[{'id':int(a['ID']),'name':a['AnimName'],'frames':int(a['FrameCount']),
              'sprite_ids':[int(v) for v in a['FrameArray'].split()[:int(a['FrameCount'])]],
              'opposing_anim':int(a['OpposingAnim'])} for a in animations],
            'move_index':[{'id':int(m['ID']),'name':m['MoveName']} for m in moves]},indent=2)+'\n')
        folderdata={}
        for n in z.namelist():
            m=re.search(r'/Data/Wrestler/([^/]+)/([^/]+\.sml)$',n)
            if m:folderdata.setdefault(m[1],{})[m[2]]=z.read(n)
    for part in parts:
        with zipfile.ZipFile(part) as z:
            bad=z.testzip()
            if bad:raise ValueError('failed ZIP CRC '+part.name+': '+bad)
            archive_hashes.append({'name':part.name,'sha256':hashlib.sha256(part.read_bytes()).hexdigest()})
            for fn in z.namelist():
                m=re.search(r'/Sprites/Character/([^/]+)/wrestler\.zip$',fn)
                if not m:continue
                name=m[1];data=folderdata.get(name,{})
                if 'wrestlerData.sml' not in data:raise ValueError('missing wrestler data '+name)
                sprites=parse_array(data['wrestlerData.sml'].decode('utf-8-sig'),'Sprite')
                byid={int(s['id']):{'file':s['name'],'x':float(s['xoffset']),'y':float(s['yoffset'])} for s in sprites}
                if len(byid)!=len(sprites):raise ValueError('duplicate pose ids '+name)
                selections=parse_array(data['SuperStarWSTable.sml'].decode('utf-8-sig'),'SSuperStarWSInfo')
                zipbytes=z.read(fn)
                with zipfile.ZipFile(io.BytesIO(zipbytes)) as donor:
                    bad=donor.testzip()
                    if bad:raise ValueError(f'{name} bad SST archive: {bad}')
                    members=set(donor.namelist());sst={x for x in members if x.lower().endswith('.sst')}
                    refs=[int(v) for a in animations for v in a['FrameArray'].split()[:int(a['FrameCount'])]]
                    unresolved_ids=sorted(set(refs)-set(byid))
                    missing_names=sorted(set(v['file'] for v in byid.values())-members)
                    missing_anim_names=sorted(set(byid[v]['file'] for v in refs if v in byid)-members)
                    valid_uses=sum(v in byid and byid[v]['file'] in members for v in refs)
                    mapping=out/'mappings';mapping.mkdir(exist_ok=True)
                    (mapping/(name+'.json')).write_text(json.dumps({'sprites':{str(i):s for i,s in byid.items()}},indent=2)+'\n')
                    (out/'selections').mkdir(exist_ok=True)
                    (out/'selections'/(name+'.json')).write_text(json.dumps(selections,indent=2)+'\n')
                    row.append({'source_character':name,'source_part':part.name,
                      'nested_archive':fn,'archive_sha256':hashlib.sha256(zipbytes).hexdigest(),
                      'sprite_position_ids':len(byid),'sst_files':len(sst),
                      'animation_frame_references_total':len(refs),'animation_frame_references_resolved':valid_uses,
                      'unresolved_sprite_ids':unresolved_ids,'missing_sst_names':missing_names,
                      'missing_animation_sst_names':missing_anim_names,
                      'move_selection_groups':len(selections),
                      'source_data_files':sorted(data),
                      'native_slot':None,'native_playable':False})
    names=[i['source_character'] for i in row]
    if len(names)!=len(set(names)):raise ValueError('duplicate wrestler')
    row.sort(key=lambda x:x['source_character'])
    report={'source':'extracted WrestleFest Premium 1.07, five provided ZIP parts',
      'archive_count':len(parts),'source_wrestler_packages':len(row),
      'source_sprite_position_entries':sum(x['sprite_position_ids'] for x in row),
      'source_sst_files':sum(x['sst_files'] for x in row),
      'source_animation_entries':len(animations),
      'source_move_entries':len(moves),
      'source_frame_uses_per_wrestler':sum(int(a['FrameCount']) for a in animations),
      'source_frame_uses_resolved':sum(x['animation_frame_references_resolved'] for x in row),
      'source_frame_uses_all':sum(x['animation_frame_references_total'] for x in row),
      'wrestlers_without_full_coverage':[x['source_character'] for x in row if x['animation_frame_references_resolved']!=x['animation_frame_references_total']],
      'source_part_hashes':archive_hashes,'characters':row,
      'source_verification':'ZIP CRC+SML typed-array count+asset existence',
      'runtime_status':'source indexed, NOT 1991-native integrated/visually certified'}
    (out/'collection_report.json').write_text(json.dumps(report,indent=2)+'\n')
    return report
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--part',type=Path,action='append',required=True)
    p.add_argument('--out',type=Path,required=True);a=p.parse_args()
    r=discover(sorted(a.part),a.out)
    print(json.dumps({k:v for k,v in r.items() if k not in ('characters','source_part_hashes')},indent=2))
