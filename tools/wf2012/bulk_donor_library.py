#!/usr/bin/env python3
"""Bulk source-ID sprite and animation library. Reads owned local donor sources.
It intentionally does not assign native 1991 gameplay pose IDs or infer timing.
Public tooling contains no private sprites/source tables or licensed-game ROMs.
"""
from __future__ import annotations
import argparse,csv,hashlib,json,struct,zipfile
from pathlib import Path
from PIL import Image,ImageOps,ImageDraw

CANVAS=(256,320)
ORIGIN=(128,176)
RATIO_NUM,RATIO_DEN=41,100

def scale(v):
    f=abs(float(v))*RATIO_NUM/RATIO_DEN
    n=int(f+0.5)
    return n if v>=0 else -n

def decode_sst(data):
    if len(data)<276 or (data[:6]!=bytes.fromhex('007473730100') or data[6:8] not in (bytes.fromhex('6d4b'),bytes.fromhex('6800'))):
        raise ValueError('unrecognized SST data/signature')
    w,h=struct.unpack_from('<II',data,8)
    if struct.unpack_from('<H',data,16)[0]!=0x43 or not 1<=w<=8192 or not 1<=h<=8192 or len(data)!=276+w*h:
        raise ValueError('malformed SST payload')
    palette=[((p>>12&15)*17,(p>>8&15)*17,(p>>4&15)*17,(p&15)*17)
             for p in struct.unpack_from('<128H',data,20)]
    im=Image.new('RGBA',(w,h));im.putdata([palette[i&127] for i in data[276:]])
    return im

def validate_tables(sprites,animations,moves,selections):
    ids={int(k) for k in sprites}
    if len(ids)!=len(sprites):raise ValueError('duplicate sprite ids')
    aid=set();frame_uses=0
    for a in animations:
        i=int(a['id']);f=a['frame_sprite_ids']
        if i in aid:raise ValueError('duplicate animation id')
        aid.add(i)
        if a['frame_count']!=len(f):raise ValueError('frame count mismatch')
        if any(int(x) not in ids for x in f):raise ValueError('animation references absent sprite id')
        frame_uses+=len(f)
    mid={int(m['ID']) for m in moves}
    if len(mid)!=len(moves):raise ValueError('duplicate move id')
    for g in selections:
        if g['list_count']!=len(g['attack_ids']):raise ValueError('selection count mismatch')
        for field in ('energy_modifiers','motion_modifiers','score_weights'):
            if len(g[field])!=g['list_count']:raise ValueError('selection vector mismatch')
        if any(int(i) not in mid for i in g['attack_ids']):raise ValueError('unknown move in selection')
    return {'source_sprite_ids':len(ids),'animation_definitions':len(aid),'frame_uses':frame_uses,
            'move_definitions':len(mid),'selection_groups':len(selections)}

def import_donor(donor,mapping,animations,moves,selections,out,write_png=True):
    out.mkdir(parents=True,exist_ok=True)
    sprites=json.loads(mapping.read_text())['sprites']; a=json.loads(animations.read_text());
    m=json.loads(moves.read_text()); g=json.loads(selections.read_text())
    metrics=validate_tables(sprites,a,m,g)
    sprite_dir=out/'source_sprite_id_41pct';sprite_dir.mkdir(exist_ok=True)
    rows=[];dec_cache={};sha_cache={};thumbs=[]
    with zipfile.ZipFile(donor) as z:
        bad=z.testzip()
        if bad:raise ValueError('ZIP corrupted: '+bad)
        sst_files={n for n in z.namelist() if n.lower().endswith('.sst')}
        for sid,info in sorted(sprites.items(),key=lambda r:int(r[0])):
            fn=info['file']
            if fn not in sst_files:raise ValueError('missing source '+fn)
            if fn not in dec_cache:
                raw=z.read(fn);dec_cache[fn]=decode_sst(raw);sha_cache[fn]=hashlib.sha256(raw).hexdigest()
            img=dec_cache[fn];scaled=img.resize((max(1,scale(img.width)),max(1,scale(img.height))),Image.Resampling.NEAREST)
            x=ORIGIN[0]-scale(float(info['x']));y=ORIGIN[1]-scale(float(info['y']))
            visible=scaled.getchannel('A').getbbox()
            visible_abs=(x+visible[0],y+visible[1],x+visible[2],y+visible[3]) if visible else (0,0,0,0)
            clipped=bool(visible and (visible_abs[0]<0 or visible_abs[1]<0 or visible_abs[2]>CANVAS[0] or visible_abs[3]>CANVAS[1]))
            if write_png:
                canvas=Image.new('RGBA',CANVAS);canvas.alpha_composite(scaled,(x,y))
                canvas.save(sprite_dir/f'{int(sid):04}.png',optimize=True)
            rows.append({'source_sprite_id':int(sid),'sst_file':fn,'sst_sha256':sha_cache[fn],
                         'source_width':img.width,'source_height':img.height,
                         'scaled_width':scaled.width,'scaled_height':scaled.height,
                         'canvas_x':x,'canvas_y':y,'visible_bbox':str(visible_abs),'clipped':int(clipped),
                         'render_status':'library_only_not_native_approved'})
            if len(thumbs)<64 and int(sid) in {int(x) for x in range(64)}:
                t=scaled.copy();t.thumbnail((84,92),Image.Resampling.NEAREST);thumbs.append((int(sid),t))
        metrics.update({'distinct_sst_files':len(dec_cache),'donor_sst_members':len(sst_files),
                        'all_sst_decoded':len(dec_cache)==len(sst_files),
                        'clipped_source_canvas_entries':sum(r['clipped'] for r in rows),
                        'source_zip_sha256':hashlib.sha256(donor.read_bytes()).hexdigest(),
                        'scale':'41/100 exactly, integer rounding nearest half away',
                        'target':'source-ID sprite staging, not native gameplay pose mapping',
                        'gameplay':'not certified','source_frame_timing':'unknown, not inferred'})
    with (out/'sprite_index.csv').open('w',newline='') as f:
        wr=csv.DictWriter(f,list(rows[0]));wr.writeheader();wr.writerows(rows)
    (out/'animation_catalog.json').write_text(json.dumps(a,indent=2)+'\n')
    (out/'move_catalog.json').write_text(json.dumps(m,indent=2)+'\n')
    (out/'move_selection.json').write_text(json.dumps(g,indent=2)+'\n')
    (out/'inventory.json').write_text(json.dumps(metrics,indent=2)+'\n')
    if thumbs:
        atlas=Image.new('RGBA',(8*96,8*120),(18,22,30,255));draw=ImageDraw.Draw(atlas)
        for i,(sid,thumb) in enumerate(thumbs):
            tx=(i%8)*96;ty=(i//8)*120;atlas.alpha_composite(thumb,(tx+(96-thumb.width)//2,ty))
            draw.text((tx+8,ty+96),f'ID {sid}',fill='white')
        atlas.convert('RGB').save(out/'source_sample_atlas.png')
    return metrics

def inspect_rom(rom,out):
    with zipfile.ZipFile(rom) as z:
        bad=z.testzip()
        if bad:raise ValueError('ROM container corrupted: '+bad)
        entries=[{'name':i.filename,'size':i.file_size,'crc32':f'{i.CRC:08x}'} for i in z.infolist() if not i.is_dir()]
    report={'kind':'arcade_rom_components','source_sha256':hashlib.sha256(rom.read_bytes()).hexdigest(),
            'rom_components':len(entries),'members':entries,
            'decoded_graphics':False,'wrestler_sprite_implementations_verified':0,
            'note':'ROM integrity/inventory is NOT sprite decoding or native wrestler integration.'}
    out.mkdir(parents=True,exist_ok=True)
    (out/'rom_inventory.json').write_text(json.dumps(report,indent=2)+'\n')
    return report

def main():
    p=argparse.ArgumentParser();sub=p.add_subparsers(dest='cmd',required=True)
    d=sub.add_parser('2012');d.add_argument('--donor',type=Path,required=True)
    for n in ('mapping','animations','moves','selections','out'):d.add_argument('--'+n,type=Path,required=True)
    r=sub.add_parser('rom');r.add_argument('--rom',type=Path,required=True);r.add_argument('--out',type=Path,required=True)
    args=p.parse_args()
    report=import_donor(args.donor,args.mapping,args.animations,args.moves,args.selections,args.out) if args.cmd=='2012' else inspect_rom(args.rom,args.out)
    print(json.dumps({k:v for k,v in report.items() if k!='members'},indent=2))
if __name__=='__main__':main()
