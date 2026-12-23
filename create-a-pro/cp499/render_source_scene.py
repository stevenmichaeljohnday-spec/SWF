#!/usr/bin/env python3
"""CP499 exploratory source-pixel room compositor â no generated artwork.

Composites original YYTEX frame-zero crops at CP498 static room coordinates.
It deliberately does NOT assert runtime visibility flags, depth correctness,
original sprite origins, draw-event rendering, or complete scene equivalence.
"""
from __future__ import annotations
import csv, hashlib, json, subprocess, tempfile, sys
from pathlib import Path
from PIL import Image, ImageDraw
ROOT=Path(__file__).resolve().parent
CP498=ROOT.parent/'CP498'
CP482=Path(sys.argv[1])
ROOM=sys.argv[2] if len(sys.argv)>2 else 'rm_bwoRing'
E=CP482/'evidence'; P=CP482/'private'
assert (P/'data.win').is_file()
assert hashlib.sha256((P/'data.win').read_bytes()).hexdigest()=='f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10'
R=list(csv.DictReader((CP498/'rooms.csv').open()))
room=next(x for x in R if x['name']==ROOM)
W,H=int(room['width']),int(room['height'])
assert 0<W<=4096 and 0<H<=4096
layers=list(csv.DictReader((CP498/'layers.csv').open()))
depth={(x['room_id'],x['layer_id']):int(x['depth']) for x in layers}
bgs=[dict(x,depth=int(x['layer_depth']),mode='background') for x in csv.DictReader((CP498/'background_sprite_registry.csv').open()) if x['room']==ROOM and int(x['sprite_id'])>=0]
assets=[dict(x,depth=depth[(x['room_id'],x['layer_id'])],mode='asset') for x in csv.DictReader((CP498/'asset_placements.csv').open()) if x['room']==ROOM]
frame={int(x['sprite_id']):x for x in csv.DictReader((E/'CP481_source_frame_crosswalk.csv').open()) if int(x['ordinal'])==0}
tex={int(x['texture_id']):x for x in csv.DictReader((E/'retro_texture_atlas_bank.csv').open())}
exe=E/'swf482_decode'
assert exe.is_file()
scene=Image.new('RGBA',(W,H),(0,0,0,0));atlasses={}; drawn=[];missing=[]
with tempfile.TemporaryDirectory(prefix='swf499_') as tmp:
    for rec in sorted(bgs+assets,key=lambda x:-int(x['depth'])):
        sid=int(rec['sprite_id'])
        if sid not in frame:missing.append([sid,'no-frame']);continue
        f=frame[sid]; info=tex[int(f['texture_id'])];filename=info['original_file']
        if not filename:missing.append([sid,'nonexternal-atlas']);continue
        if filename not in atlasses:
            raw=Path(tmp)/'atlas.rgba'
            proc=subprocess.run([str(exe),str(P/filename),str(raw)],capture_output=True,text=True)
            assert proc.returncode==0,(filename,proc.stderr)
            w,h=int(info['width']),int(info['height'])
            pixels=raw.read_bytes();raw.unlink();assert len(pixels)==w*h*4
            atlasses[filename]=Image.frombytes('RGBA',(w,h),pixels)
        a=atlasses[filename]
        x,y,w,h=[int(f[k]) for k in ('source_x','source_y','source_w','source_h')]
        ox,oy,cw,ch=[int(f[k]) for k in ('offset_x','offset_y','canvas_w','canvas_h')]
        assert 0<=x and 0<=y and w>0 and h>0 and x+w<=a.width and y+h<=a.height
        crop=a.crop((x,y,x+w,y+h))
        sprite=Image.new('RGBA',(cw,ch),(0,0,0,0));sprite.alpha_composite(crop,(ox,oy))
        if rec['mode']=='background':
            pos=(round(float(rec['layer_offset_x'])),round(float(rec['layer_offset_y'])))
            alpha=1.0
        else:
            pos=(int(rec['x']),int(rec['y']))
            sx,sy=float(rec['scale_x']),float(rec['scale_y'])
            if sx<0:sprite=sprite.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
            if sy<0:sprite=sprite.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
            if sx!=1 or sy!=1:
                sprite=sprite.resize((max(1,round(sprite.width*abs(sx))),max(1,round(sprite.height*abs(sy)))),Image.Resampling.NEAREST)
            alpha=min(1.0,max(0.0,float(rec['alpha'])))
        if alpha!=1:
            a_channel=sprite.getchannel('A').point(lambda v:round(v*alpha));sprite.putalpha(a_channel)
        scene.alpha_composite(sprite,pos)
        drawn.append(dict(sprite_id=sid,sprite=rec['sprite'],mode=rec['mode'],layer=rec['layer'],layer_depth=int(rec['depth']),x=pos[0],y=pos[1],source_file=filename))
for a in atlasses.values():a.close()
previews=ROOT/'previews';previews.mkdir(exist_ok=True)
out=previews/(ROOM+'_frame0_source_composite_PROVISIONAL.png')
scene.save(out)
report=dict(room=ROOM,source_dimensions=[W,H],sprite_layers_drawn=len(drawn),background_layers_drawn=sum(x['mode']=='background' for x in drawn),asset_placements_drawn=sum(x['mode']=='asset' for x in drawn),original_atlas_pages_used=len(atlasses),not_resolved=missing,preview_sha256=hashlib.sha256(out.read_bytes()).hexdigest(),not_certified=['runtime draw visibility','dynamic objects','background parallax and color transforms','sprite origins and depth rendering','native in-engine pixel equivalence'])
(previews/(ROOM+'_preview_manifest.json')).write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report,indent=2))
