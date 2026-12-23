#!/usr/bin/env python3
"""Non-generative contact sheet: recovered 2012 source samples, never native match art."""
import argparse
import io
import json
from pathlib import Path
import zipfile
from PIL import Image, ImageDraw

SCENES=[('Randy Savage',11,'Bodyslam / attacker'),('Animal',12,'Bodyslam / receiver'),
        ('Undertaker',19,'Suplex / attacker'),('Jake the Snake',20,'Suplex / receiver')]

def build(catalogue:Path,frames:Path,bundle:Path,out:Path):
    table=json.loads(catalogue.read_text())['animations']
    actors={x['name']:x for x in json.loads(frames.read_text())['actors']}
    cols=6;cellw=172;cellh=183
    sheet=Image.new('RGB',(cols*cellw,len(SCENES)*cellh),(27,29,36))
    d=ImageDraw.Draw(sheet)
    with zipfile.ZipFile(bundle) as zip:
        for row,(actor,clip,title) in enumerate(SCENES):
            animation=table[clip]
            assert animation['frame_count']>=cols
            for ordinal in range(cols):
                item=actors[actor]['frames'][animation['frames'][ordinal]]
                if item['is_placeholder']:
                    raise ValueError('source preview cannot substitute a placeholder: '+actor)
                img=Image.open(io.BytesIO(zip.read('private-wf2012/frames/'+item['key']+'.png'))).convert('RGBA')
                x=ordinal*cellw;y=row*cellh
                if img.width>cellw-12 or img.height>cellh-48:
                    raise ValueError('source pixel clipping refused; increase canvas')
                sheet.paste(img,(x+(cellw-img.width)//2,y+28+(cellh-40-img.height)//2),img)
                d.text((x+5,y+5),f'{actor} | {title}'[:26],fill='white')
                d.text((x+5,y+cellh-19),f'source sample {ordinal}, sprite ID {animation["frames"][ordinal]}',fill=(180,180,185))
    out.parent.mkdir(parents=True,exist_ok=True)
    sheet.save(out)
    return out
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--catalogue',type=Path,required=True);p.add_argument('--frames',type=Path,required=True)
    p.add_argument('--bundle',type=Path,required=True);p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();print(build(a.catalogue,a.frames,a.bundle,a.out))
