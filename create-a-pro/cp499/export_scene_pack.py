#!/usr/bin/env python3
"""CP499 original-pixel source sprite packet for native SDL2 compositor.

Runtime flags, scroll offsets, draw events and visual treatment are deliberately
excluded: all-static-source-layers proof of reproducible native compositing.
"""
from __future__ import annotations
import csv,hashlib,json,struct,subprocess,sys,tempfile
from pathlib import Path
from PIL import Image
BASE=Path(__file__).resolve().parent
CP499=BASE.parent
CP498=CP499.parent/'CP498'
ROOT=Path(sys.argv[1])
ROOM=sys.argv[2] if len(sys.argv)>2 else 'rm_bwoRing'
assert (ROOT/'private/data.win').is_file(), 'Missing CP482 private/data.win'
assert hashlib.sha256((ROOT/'private/data.win').read_bytes()).hexdigest()=='f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10'
def csvdata(path):return list(csv.DictReader(path.open(newline='')))
room=next(r for r in csvdata(CP498/'rooms.csv') if r['name']==ROOM)
w,h=int(room['width']),int(room['height'])
assert 0<w<=4096 and 0<h<=4096
layer_rows=csvdata(CP498/'layers.csv')
depths={(r['room_id'],r['layer_id']):int(r['depth']) for r in layer_rows}
bgs=[dict(r,mode='background',depth=int(r['layer_depth'])) for r in csvdata(CP498/'background_sprite_registry.csv') if r['room']==ROOM and int(r['sprite_id'])>=0]
assets=[dict(r,mode='asset',depth=depths[(r['room_id'],r['layer_id'])]) for r in csvdata(CP498/'asset_placements.csv') if r['room']==ROOM]
frames={int(r['sprite_id']):r for r in csvdata(ROOT/'evidence/CP481_source_frame_crosswalk.csv') if int(r['ordinal'])==0}
tex={int(r['texture_id']):r for r in csvdata(ROOT/'evidence/retro_texture_atlas_bank.csv')}
exe=ROOT/'evidence/swf482_decode';assert exe.is_file()
records=[];unresolved=[]
with tempfile.TemporaryDirectory(prefix='swf499native_') as tmp:
    atlases={}
    for item in sorted(bgs+assets,key=lambda r:-int(r['depth'])):
        sid=int(item['sprite_id'])
        if sid not in frames:
            unresolved.append({'sprite_id':sid,'reason':'no frame zero'});continue
        f=frames[sid];info=tex[int(f['texture_id'])]
        fname=info['original_file']
        if not fname:
            unresolved.append({'sprite_id':sid,'reason':'nonexternal atlas'});continue
        if fname not in atlases:
            raw=Path(tmp)/'atlas.rgba'
            proc=subprocess.run([str(exe),str(ROOT/'private'/fname),str(raw)],capture_output=True,text=True)
            assert proc.returncode==0,(fname,proc.stderr)
            aw,ah=int(info['width']),int(info['height'])
            raw_bytes=raw.read_bytes();assert len(raw_bytes)==aw*ah*4
            atlases[fname]=Image.frombytes('RGBA',(aw,ah),raw_bytes)
        x,y,cw,ch=[int(f[z]) for z in ('source_x','source_y','source_w','source_h')]
        ox,oy,sw,sh=[int(f[z]) for z in ('offset_x','offset_y','canvas_w','canvas_h')]
        assert x>=0 and y>=0 and x+cw<=atlases[fname].width and y+ch<=atlases[fname].height
        sprite=Image.new('RGBA',(sw,sh),(0,0,0,0))
        sprite.alpha_composite(atlases[fname].crop((x,y,x+cw,y+ch)),(ox,oy))
        if item['mode']=='background':
            px,py=round(float(item['layer_offset_x'])),round(float(item['layer_offset_y']))
        else:
            px,py=int(item['x']),int(item['y'])
            sx,sy=float(item['scale_x']),float(item['scale_y'])
            if sx<0:sprite=sprite.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
            if sy<0:sprite=sprite.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
            if sx!=1 or sy!=1:
                sprite=sprite.resize((max(1,round(sw*abs(sx))),max(1,round(sh*abs(sy)))),Image.Resampling.NEAREST)
            alpha=max(0,min(1,float(item['alpha'])))
            if alpha<1:
                sprite.putalpha(sprite.getchannel('A').point(lambda value:round(value*alpha)))
        rgba=sprite.tobytes(); iw,ih=sprite.size
        records.append((px,py,iw,ih,rgba,dict(sprite_id=sid,source_sprite=item['sprite'],original_atlas=fname,layer=item['layer'],depth=item['depth'],mode=item['mode'],position=[px,py],dimensions=[iw,ih],rgba_sha256=hashlib.sha256(rgba).hexdigest())))
    for img in atlases.values():img.close()
BASE.joinpath('scenes').mkdir(exist_ok=True)
pack=BASE/'scenes'/f'{ROOM}.swf499'
with pack.open('wb') as out:
    out.write(struct.pack('<8sIII',b'SWF499P1',w,h,len(records)))
    for px,py,iw,ih,data,meta in records:
        out.write(struct.pack('<iiIII',px,py,iw,ih,len(data)))
        out.write(data)
manifest={'room':ROOM,'source_width':w,'source_height':h,'source_record_count':len(records),'unresolved':unresolved,'source_records':[r[5] for r in records],'packet_sha256':hashlib.sha256(pack.read_bytes()).hexdigest(),'limitations':['no donor runtime visibility','no original draw-events','no dynamic entities','no approved RetroMania artistic conversion']}
(BASE/'scenes'/f'{ROOM}.json').write_text(json.dumps(manifest,indent=2)+'\n')
print(json.dumps({'room':ROOM,'records':len(records),'unresolved':len(unresolved),'packet':str(pack),'bytes':pack.stat().st_size,'sha256':manifest['packet_sha256']},indent=2))
