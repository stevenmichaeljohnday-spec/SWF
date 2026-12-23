#!/usr/bin/env python3
"""Lossless 1989 WWF Superstars André source-stance native package.

Exactly ONE reviewed original 1989 source pose. No colour changes, scaling,
generated poses or synthetic pixels. Test slot 20 inherits Earthquake's
1991 mechanics and base fallback; NOT an independent playable André.
"""
from __future__ import annotations
import argparse
import hashlib
import json
from pathlib import Path
from PIL import Image

EXPECTED_SOURCE_RGBA = '3d3cde1ff5d7d2dbc3db822378bdd9ab70cb8b7b5222e4673699a2edf770072d'
SLOT = 20
BASE = 8
TILE = 16
CANVAS = (256,320)
ORIGIN = (128,176)
ARENA = 0x10000+(SLOT-12)*0x6000

def original_xbgr444(r:int,g:int,b:int)->int:
    if any(type(c) is not int or c<0 or c>255 or c%17 for c in (r,g,b)):
        raise ValueError('non-source 4-bit colour channel')
    return ((b//17)<<8)|((g//17)<<4)|(r//17)

def native_direct_tiles(rgba:Image.Image):
    colors=set(rgba.get_flattened_data() if hasattr(rgba,'get_flattened_data') else rgba.getdata())
    if any(a not in (0,255) for r,g,b,a in colors):
        raise ValueError('original pixel has non-binary alpha')
    if any((r,g,b)!=(0,0,0) for r,g,b,a in colors if a==0):
        raise ValueError('nonzero transparent RGB')
    opaque=sorted({(r,g,b) for r,g,b,a in colors if a==255})
    if len(opaque)!=15:raise ValueError('expected exactly 15 original opaque colours')
    pens=[0]+[original_xbgr444(*rgb) for rgb in opaque]
    if len(set(pens[1:]))!=15:raise ValueError('opaque palette collision')
    lookup={rgb:i+1 for i,rgb in enumerate(opaque)}
    grid=[];records=[]
    x0=ORIGIN[0]-rgba.width//2
    y0=ORIGIN[1]-rgba.height+3
    for ty in range(0,rgba.height,TILE):
        for tx in range(0,rgba.width,TILE):
            sub=rgba.crop((tx,ty,min(tx+TILE,rgba.width),min(ty+TILE,rgba.height)))
            if sub.getchannel('A').getbbox() is None:continue
            data=[0]*256
            for yy in range(sub.height):
                for xx in range(sub.width):
                    r,g,b,a=sub.getpixel((xx,yy))
                    if a==255:data[yy*TILE+xx]=lookup[(r,g,b)]
            idx=len(grid)
            grid.append(data)
            records.append({'tile':ARENA+idx,'x':x0+tx-ORIGIN[0],
                            'y':ORIGIN[1]-(y0+ty),'flipx':0,
                            'flipy':0,'chain':0,'pal':BASE})
    if not grid or len(grid)>0x5fe0:raise ValueError('invalid native tile budget')
    sheet=Image.new('P',(256,((len(grid)+15)//16)*16),0)
    rgb=[]
    for w in pens:rgb.extend([(w&15)*17,((w>>4)&15)*17,((w>>8)&15)*17])
    sheet.putpalette(rgb+[0]*(768-len(rgb)))
    for i,data in enumerate(grid):
        tile=Image.new('P',(16,16),0);tile.putdata(data)
        sheet.paste(tile,((i%16)*16,(i//16)*16))
    flipped=[{**r,'x':-r['x'],'flipx':1} for r in records]
    return sheet,pens,records,flipped,(x0,y0)

def restore_direct_tiles(sheet:Image.Image,pens:list[int],records:list[dict])->Image.Image:
    indices=list(sheet.get_flattened_data() if hasattr(sheet,'get_flattened_data') else sheet.getdata())
    result=Image.new('RGBA',CANVAS,(0,0,0,0))
    p=result.load()
    for record in records:
        tid=record['tile']-ARENA
        sx=(tid%16)*16;sy=(tid//16)*16
        ox=ORIGIN[0]+record['x'];oy=ORIGIN[1]-record['y']
        for yy in range(16):
            for xx in range(16):
                k=indices[(sy+yy)*sheet.width+sx+xx]
                if k:
                    w=pens[k]
                    p[ox+xx,oy+yy]=((w&15)*17,((w>>4)&15)*17,((w>>8)&15)*17,255)
    return result

def source_select_avatar(rgba:Image.Image)->Image.Image:
    """Temporary 80x80 SELECT cell, 1:1 original pixels; no source portrait claims."""
    if rgba.mode!='RGBA' or rgba.size!=(49,102):
        raise ValueError('source sprite dimensions invalid')
    avatar=Image.new('RGBA',(80,80),(0,0,0,0))
    avatar.paste(rgba.crop((0,6,49,86)),(15,0))
    if avatar.crop((15,0,64,80)).tobytes()!=rgba.crop((0,6,49,86)).tobytes():
        raise ValueError('source-derived select pixels changed')
    return avatar

def stage(source:Path,out:Path):
    if out.exists():raise ValueError('refusing existing destination')
    if not source.is_file():raise ValueError('source image missing')
    with Image.open(source) as im:rgba=im.convert('RGBA')
    if rgba.size!=(49,102):raise ValueError('source dimensions changed')
    digest=hashlib.sha256(rgba.tobytes()).hexdigest()
    if digest!=EXPECTED_SOURCE_RGBA:raise ValueError('original source RGBA changed')
    sheet,pens,records,flipped,(x0,y0)=native_direct_tiles(rgba)
    original=Image.new('RGBA',CANVAS,(0,0,0,0))
    original.paste(rgba,(x0,y0))
    if restore_direct_tiles(sheet,pens,records).tobytes()!=original.tobytes():
        raise ValueError('native tile roundtrip not byte-perfect')
    dest=out/'mods'/'superstars89_andre'/'wrestlers'/str(SLOT)
    dest.mkdir(parents=True)
    sheet.save(dest/'sheet.png')
    (dest/'tiles.json').write_text(json.dumps({'count':len(records),'tiles':[r['tile'] for r in records]})+'\n')
    (dest/'poses.json').write_text(json.dumps({'poses':{'0':{'own':records,'own_f':flipped}}},separators=(',',':'))+'\n')
    (dest/'palette.json').write_text(json.dumps({'pens':pens})+'\n')
    (dest/'wrestler.json').write_text(json.dumps({
        'clone_of':BASE,'body_class':4,'name':'ANDRE THE GIANT',
        'skin':'andre89_original_stance',
        'note':'ONE authentic 1989 pose; temporary Earthquake mechanics and fallback; NOT completed independent André.'
    },indent=2)+'\n')
    select=out/'mods'/'superstars89_andre'/'select'
    select.mkdir()
    source_select_avatar(rgba).save(select/'20.png')
    (out/'profiles').mkdir()
    (out/'profiles'/'cp434-andre-lab.json').write_text('{"mods":["superstars89_andre"],"mode":"tag"}\n')
    report={
        'schema':'swf.cp434.andre-source-stage.v1',
        'source':'WWF Superstars 1989, CP426 original compositor',
        'source_rgba_sha256':digest,'original_source_dimensions':list(rgba.size),
        'source_visible_colors':15,'source_palette_xbgr444':pens,
        'original_rgba_to_native_package_roundtrip_byte_identical':True,
        'source_original_pixels_only':True,'recolor':False,'interpolation':False,
        'wrestler':'Andre the Giant','slot':SLOT,'provisional_native_mechanics_base':BASE,
        'native_body_class':'giant','native_pose_count':1,'native_tile_count':len(records),
        'select_preview_source_pixels_unchanged':True,
        'select_preview_original_1989_portrait':False,
        'select_preview_dimensions':[80,80],
        'independent_moves_verified':False,'full_native_playability_verified':False,
        'independent_victim_animations_verified':False,'palette_adjustment_requested':False,
        'source_canvas_offset':[x0,y0]
    }
    (out/'source_provenance.json').write_text(json.dumps(report,indent=2)+'\n')
    return report

def main():
    a=argparse.ArgumentParser(description=__doc__)
    a.add_argument('--source',type=Path,required=True)
    a.add_argument('--out',type=Path,required=True)
    opt=a.parse_args()
    print(json.dumps(stage(opt.source,opt.out),indent=2))
if __name__=='__main__':main()
