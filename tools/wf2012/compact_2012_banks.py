#!/usr/bin/env python3
"""Convert 2012 art into *deduplicated* 41% texture banks for all wrestlers.
Each original SST is decoded once per character; 1,093 position entries
reference the bank by texture index plus authored feet-relative offset.
This avoids creating tens of thousands of duplicate 256x320 canvases.
"""
import argparse,hashlib,io,json,struct,zipfile,sys,time
from pathlib import Path
import numpy as np
from PIL import Image,ImageDraw
SST_PREFIX=bytes.fromhex('007473730100')
KNOWN_VARIANTS={bytes.fromhex('6d4b'),bytes.fromhex('6800')}

def scale(v):
    n=int(abs(float(v))*41/100+0.5)
    return n if v>=0 else -n

def decode(raw):
    if len(raw)<276 or (raw[:6]!=SST_PREFIX or raw[6:8] not in KNOWN_VARIANTS):raise ValueError('invalid SST magic')
    w,h=struct.unpack_from('<II',raw,8)
    if not (0<w<=8192 and 0<h<=8192 and struct.unpack_from('<H',raw,16)[0]==0x43 and len(raw)==276+w*h):
        raise ValueError('invalid SST dimensions')
    entries=np.frombuffer(raw,dtype='<u2',count=128,offset=20).astype(np.uint16)
    pal=np.stack([(entries>>12&15)*17,(entries>>8&15)*17,(entries>>4&15)*17,(entries&15)*17],axis=1).astype(np.uint8)
    indexes=np.frombuffer(raw,dtype=np.uint8,offset=276,count=w*h)&127
    return Image.fromarray(pal[indexes].reshape((h,w,4)),mode='RGBA')

def import_collection(parts,registry,out,limit=0):
    out.mkdir(exist_ok=True,parents=True)
    report=json.loads((registry/'collection_report.json').read_text())
    actors=report['characters']
    part_paths={p.name:p for p in parts}
    stats=[]
    for i,actor in enumerate(actors):
        if limit and i>=limit:break
        name=actor['source_character'];adir=out/name
        completed=adir/'bank_inventory.json'
        if completed.exists():
            prior=json.loads(completed.read_text())
            if (adir/'textures').exists() and len(list((adir/'textures').glob('*.png')))==actor['sst_files']:
                stats.append(prior);print(f'REUSE {i+1}/{len(actors)} {name}',flush=True);continue
        adir.mkdir(parents=True,exist_ok=True)
        mapping=json.loads((registry/'mappings'/(name+'.json')).read_text())['sprites']
        parent=part_paths[actor['source_part']]
        with zipfile.ZipFile(parent) as p:
            inner=p.read(actor['nested_archive'])
        with zipfile.ZipFile(io.BytesIO(inner)) as z:
            bad=z.testzip()
            if bad:raise ValueError(f'bad donor {name} {bad}')
            texdir=adir/'textures';texdir.mkdir(exist_ok=True)
            names=sorted({d['file'] for d in mapping.values()})
            data={};clipping=0
            for tid,filename in enumerate(names):
                im=decode(z.read(filename))
                scaled=im.resize((max(1,scale(im.width)),max(1,scale(im.height))),Image.Resampling.NEAREST)
                scaled.save(texdir/f'{tid:04}.png',compress_level=1)
                m=scaled.getchannel('A').getbbox()
                data[filename]={'texture_id':tid,'size_41':[scaled.width,scaled.height],
                                'visible_local_41':m,'original_size':[im.width,im.height],
                                'sha256':hashlib.sha256(z.read(filename)).hexdigest()}
            anchors={}
            for sid,entry in mapping.items():
                t=data[entry['file']];x=128-scale(entry['x']);y=176-scale(entry['y']);bbox=t['visible_local_41']
                clipped=bool(bbox and (x+bbox[0]<0 or y+bbox[1]<0 or x+bbox[2]>256 or y+bbox[3]>320))
                clipping+=clipped
                anchors[sid]={'texture_id':t['texture_id'],'x':x,'y':y,'clip_if_256x320_canvas':clipped,
                              'source_x':entry['x'],'source_y':entry['y']}
            (adir/'source_poses.json').write_text(json.dumps(anchors,separators=(',',':'))+'\n')
            (adir/'texture_table.json').write_text(json.dumps({'by_file':data},separators=(',',':'))+'\n')
            status={'character':name,'texture_count':len(names),'source_pose_count':len(anchors),
                    'clipped_if_preview_canvas':clipping,'original_donor_sha256':actor['archive_sha256'],
                    'scale':'exact 41/100 nearest','independent_source_identity':True,
                    'native_1991_playable':False,'visual_stage':'authentic 2012 sprites only'}
            completed.write_text(json.dumps(status,indent=2)+'\n')
            stats.append(status)
            print(f"IMPORT {i+1}/{len(actors)} {name} textures={len(names)} positions={len(anchors)} clipped={clipping}",flush=True)
    summary={'source_banks_imported':len(stats),'textures_41pct_converted':sum(x['texture_count'] for x in stats),
             'source_poses_addressable':sum(x['source_pose_count'] for x in stats),
             'clipped_preview_poses':sum(x['clipped_if_preview_canvas'] for x in stats),
             'native_gameplay_cleared':False,'characters':stats}
    (out/'all_wrestler_banks.json').write_text(json.dumps(summary,indent=2)+'\n')
    return summary
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--part',type=Path,action='append',required=True);p.add_argument('--registry',type=Path,required=True);p.add_argument('--out',type=Path,required=True);p.add_argument('--limit',type=int,default=0)
    a=p.parse_args();res=import_collection(a.part,a.registry,a.out,a.limit)
    print(json.dumps({k:v for k,v in res.items() if k!='characters'},indent=2))
