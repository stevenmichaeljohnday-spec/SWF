#!/usr/bin/env python3
"""Source-verified, lossless 1989 Superstars roster intake, no fabricated animation.

This is an incremental art-source stage. Never labels provisional poses as an
independently playable wrestler, and never substitutes 1991 clone artwork as
1989 recovered frames. Binary source artwork stays out of public GitHub.
"""
from __future__ import annotations
import argparse
import hashlib
import json
import re
import shutil
import tempfile
from pathlib import Path
from PIL import Image
from wf89_multibank_tiles import pose_tiles_multibank

ROSTER = (
    'Hulk Hogan', 'Randy Savage', 'Ultimate Warrior', 'Big Boss Man',
    'Hacksaw Jim Duggan', 'Honky Tonk Man', 'Ted DiBiase', 'Andre the Giant'
)
CANVAS=(256,320)
ORIGIN=(128,176)
TILE=16

class InvalidSource(ValueError):
    pass

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def rgba_sha(im):
    return hashlib.sha256(im.tobytes()).hexdigest()

def validate_manifest(manifest,root):
    if manifest.get('schema') != 'swf.wf89.cp435.source-intake.v1':
        raise InvalidSource('unsupported source manifest')
    actors=manifest.get('actors')
    if not isinstance(actors,list) or len(actors)!=8 or [x.get('name') for x in actors]!=list(ROSTER):
        raise InvalidSource('exact ordered eight-person historical roster required')
    slots=[x.get('candidate_slot') for x in actors]
    if any(type(s)!=int or s<16 or s>=44 for s in slots) or len(set(slots))!=8:
        raise InvalidSource('provisional slots must be unique and within 16..43')
    entries=[]
    for actor in actors:
        n=actor['name']
        if actor.get('body_class') not in ('giant','standard'):
            raise InvalidSource('invalid body class')
        if n=='Andre the Giant' and actor['body_class']!='giant':
            raise InvalidSource('Andre giant class must be preserved')
        file=actor.get('source_pose')
        if file is None:
            if actor.get('source_rgba_sha256') is not None or actor.get('source_reviewed') is True:
                raise InvalidSource('cannot approve missing original source')
            entries.append((actor,None,None,None))
            continue
        if not isinstance(file,str) or not re.fullmatch(r'[A-Za-z0-9_./-]+\.png',file):
            raise InvalidSource('invalid source relative PNG path')
        p=(root/file).resolve();base=root.resolve()
        if not p.is_relative_to(base) or not p.is_file() or p.is_symlink():
            raise InvalidSource('source outside root or absent')
        if actor.get('source_reviewed') is not True or len(str(actor.get('review_note','')))<12:
            raise InvalidSource('source actor ownership must be reviewed')
        with Image.open(p) as im:
            if im.mode != 'RGBA':raise InvalidSource('source image must be original RGBA')
            crop=im.copy()
        if crop.width>256 or crop.height>240 or crop.width<8 or crop.height<16:
            raise InvalidSource('invalid original source dimensions')
        d=rgba_sha(crop)
        if actor.get('source_rgba_sha256') != d:
            raise InvalidSource('authentic source SHA drift')
        entries.append((actor,p,crop,d))
    return entries

def xbgr(rgb):
    if len(rgb)!=3 or any(type(c)!=int or c<0 or c>255 or c%17 for c in rgb):
        raise InvalidSource('non-original 4-bit channel (refuse lossy conversion)')
    r,g,b=rgb
    return ((b//17)<<8)|((g//17)<<4)|(r//17)

def source_colors(crop):
    px=set(crop.get_flattened_data() if hasattr(crop,'get_flattened_data') else crop.getdata())
    if any(a not in (0,255) for _,_,_,a in px):
        raise InvalidSource('source uses partial opacity')
    if any((r,g,b)!=(0,0,0) for r,g,b,a in px if not a):
        raise InvalidSource('source transparent RGB is not zero')
    colors=sorted({(r,g,b) for r,g,b,a in px if a})
    if not colors: raise InvalidSource('empty actor pose')
    for c in colors:xbgr(c)
    return colors

def tile_palette_plan(crop):
    """Audit exact original per-tile colours for a future multi-bank renderer.

    A plan is not a native-pak integration: actual palette-bank allocation,
    conflict checks and per-tile bank routing must be verified separately.
    """
    tiles=[]
    for y in range(0,crop.height,TILE):
        for x in range(0,crop.width,TILE):
            sub=crop.crop((x,y,min(x+TILE,crop.width),min(y+TILE,crop.height)))
            colors={(r,g,b) for r,g,b,a in (sub.get_flattened_data() if hasattr(sub,'get_flattened_data') else sub.getdata()) if a}
            if colors:
                if len(colors)>15:
                    raise InvalidSource('original source tile exceeds one 15-colour bank')
                tiles.append((x,y,colors))
    # Largest colour sets first; deterministic tie-breaker by source location.
    tiles.sort(key=lambda t:(-len(t[2]),t[1],t[0]))
    banks=[];assigned=[]
    for x,y,colors in tiles:
        options=[(len(b|colors),i) for i,b in enumerate(banks) if len(b|colors)<=15]
        if options:
            _,idx=min(options)
            banks[idx].update(colors)
        else:
            idx=len(banks);banks.append(set(colors))
        assigned.append({'tile_origin':[x,y],'bank_index':idx,'opaque_colors':len(colors)})
    return {'required_banks_by_greedy_plan':len(banks),
            'bank_opaque_colors':[len(b) for b in banks],
            'tile_count':len(tiles),
            'max_original_colors_in_one_tile':max((len(t[2]) for t in tiles),default=0),
            'source_pixels_modified':False,
            'native_multi_bank_rendering_certified':False,
            'original_tile_to_bank_plan':sorted(assigned,key=lambda e:(e['tile_origin'][1],e['tile_origin'][0]))}

def pose_tiles(crop,colors,slot,base):
    if len(colors)>15:raise InvalidSource('requires multi-bank 1989 palette support')
    pens=[0]+[xbgr(c) for c in colors]+[0]*(15-len(colors))
    if len(set(pens[1:1+len(colors)]))!=len(colors):
        raise InvalidSource('palette collisions')
    lookup={c:i+1 for i,c in enumerate(colors)}
    ox=ORIGIN[0]-crop.width//2
    oy=ORIGIN[1]-crop.height+3
    first=0x10000+(slot-12)*0x6000
    tiles=[];records=[]
    for y in range(0,crop.height,TILE):
        for x in range(0,crop.width,TILE):
            part=crop.crop((x,y,min(x+TILE,crop.width),min(y+TILE,crop.height)))
            if part.getchannel('A').getbbox() is None:continue
            indices=[0]*256
            for py in range(part.height):
                for px in range(part.width):
                    r,g,b,a=part.getpixel((px,py))
                    if a:indices[py*TILE+px]=lookup[(r,g,b)]
            index=len(tiles)
            if index>=4096:raise InvalidSource('tile count exceeds art budget')
            tiles.append(indices)
            records.append({'tile':first+index,'x':ox+x-ORIGIN[0],
                            'y':ORIGIN[1]-(oy+y),'flipx':0,'flipy':0,
                            'chain':0,'pal':base})
    sheet=Image.new('P',(256,((len(tiles)+15)//16)*16),0)
    pal=[]
    for w in pens:pal.extend(((w&15)*17,((w>>4)&15)*17,((w>>8)&15)*17))
    sheet.putpalette(pal+[0]*(768-len(pal)))
    for i,t in enumerate(tiles):
        patch=Image.new('P',(16,16));patch.putdata(t)
        sheet.paste(patch,((i%16)*16,(i//16)*16))
    restored=Image.new('RGBA',CANVAS,(0,0,0,0))
    rd=restored.load()
    atlas=list(sheet.get_flattened_data() if hasattr(sheet,'get_flattened_data') else sheet.getdata())
    for r in records:
        tid=r['tile']-first
        sx=tid%16*16;sy=tid//16*16
        x0=ORIGIN[0]+r['x'];y0=ORIGIN[1]-r['y']
        for yy in range(16):
            for xx in range(16):
                idx=atlas[(sy+yy)*sheet.width+(sx+xx)]
                if idx:
                    w=pens[idx]
                    rd[x0+xx,y0+yy]=((w&15)*17,((w>>4)&15)*17,((w>>8)&15)*17,255)
    original=Image.new('RGBA',CANVAS,(0,0,0,0))
    original.paste(crop,(ox,oy))
    if original.tobytes()!=restored.tobytes():
        raise InvalidSource('native package changes source pixels')
    return sheet,pens,records



def build(manifest_path,root,out):
    if out.exists():raise InvalidSource('destination exists; refusing overwrite')
    root=root.resolve()
    if not root.is_dir():raise InvalidSource('source root missing')
    source_json=json.loads(manifest_path.read_text())
    entries=validate_manifest(source_json,root)
    # All validations run before creating anything in destination.
    staged=[];report=[]
    for actor,path,crop,d in entries:
        item={'name':actor['name'],'candidate_slot':actor['candidate_slot'],
              'body_class':actor['body_class'],'portrait_reviewed':False,
              'hud_reviewed':False,'independent_playable':False,
              'authentic_animation_sequence_verified':False,
              'native_wrestler_slot_fully_allocated':False}
        if crop is None:
            item['status']='SOURCE_POSE_NOT_RECOVERED'
        else:
            colors=source_colors(crop)
            item.update(status='SOURCE_REVIEWED',source_rgba_sha256=d,
                        source_file_sha256=sha(path),
                        source_size=list(crop.size),original_opaque_colors=len(colors),
                        original_1989_pixels_preserved=True)
            if len(colors)>15:
                item['multibank_source_plan']=tile_palette_plan(crop)
                sheet,palettes,records=pose_tiles_multibank(crop,actor['candidate_slot'],actor.get('temporary_mechanics_base',0),item['multibank_source_plan'])
                item.update(status='SOURCE_POSE_STAGED_MULTIBANK_LOSSLESS',native_pose_staged=True,
                            native_pose_count=1,native_tiles=len(records),
                            palette_banks=len(palettes),native_multibank_visual_verified=False)
                staged.append((actor,crop,sheet,palettes,records))
            else:
                sheet,pens,records=pose_tiles(crop,colors,actor['candidate_slot'],actor.get('temporary_mechanics_base',0))
                item.update(status='SOURCE_POSE_STAGED_LOSSLESS',native_pose_staged=True,
                            native_pose_count=1,native_tiles=len(records),palette_banks=1,
                            palette_pens=pens)
                staged.append((actor,crop,sheet,[pens],records))
        report.append(item)
    out.parent.mkdir(parents=True,exist_ok=True)
    tmp=Path(tempfile.mkdtemp(prefix='.cp435-bulk-',dir=out.parent))
    try:
        for actor,crop,sheet,palettes,records in staged:
            folder=tmp/'mods'/'superstars89_bulk'/'wrestlers'/str(actor['candidate_slot'])
            folder.mkdir(parents=True)
            sheet.save(folder/'sheet.png')
            (folder/'tiles.json').write_text(json.dumps({'count':len(records),'tiles':[r['tile'] for r in records]})+'\n')
            flipped=[{**r,'x':-r['x'],'flipx':1} for r in records]
            (folder/'poses.json').write_text(json.dumps({'poses':{'0':{'own':records,'own_f':flipped}}},separators=(',',':'))+'\n')
            (folder/'palette.json').write_text(json.dumps({'pens':palettes[0]})+'\n')
            if len(palettes)>1:
                (folder/'palette2.json').write_text(json.dumps({'pens':palettes[1]})+'\n')
            (folder/'wrestler.json').write_text(json.dumps({'name':actor['name'].upper(),
                'clone_of':actor.get('temporary_mechanics_base',0),
                'body_class':4 if actor['body_class']=='giant' else 0,
                'source':'Authentic original 1989 single standing pose',
                'not_complete':True,'placeholder_combat_inherited':True},indent=2)+'\n')
        (tmp/'profiles').mkdir()
        (tmp/'profiles'/'cp435-superstars-bulk-lab.json').write_text('{"mods":["superstars89_bulk"],"mode":"tag"}\n')
        summary={'schema':'swf.wf89.cp435.stage-report.v1','roster_total':8,
                 'original_source_poses_available':sum(x['status']!='SOURCE_POSE_NOT_RECOVERED' for x in report),
                 'lossless_native_poses_staged':len(staged),
                 'multibank_blocked':sum('MULTIBANK' in x['status'] and not x['native_pose_staged'] for x in report if 'native_pose_staged' in x),
                 'multibank_native_poses_staged':sum(x['status']=='SOURCE_POSE_STAGED_MULTIBANK_LOSSLESS' for x in report),
                 'source_missing':sum(x['status']=='SOURCE_POSE_NOT_RECOVERED' for x in report),
                 'independent_playable_wrestlers':0,
                 'source_pixels_regenerated':0,'source_pixels_recolored':0,
                 'original_palette_preserved':True,'actors':report}
        (tmp/'bulk_source_report.json').write_text(json.dumps(summary,indent=2)+'\n')
        tmp.rename(out)
        return summary
    except BaseException:
        shutil.rmtree(tmp,ignore_errors=True)
        raise

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--manifest',type=Path,required=True)
    p.add_argument('--source-root',type=Path,required=True)
    p.add_argument('--out',type=Path,required=True)
    a=p.parse_args()
    print(json.dumps(build(a.manifest,a.source_root,a.out),indent=2))
if __name__=='__main__':main()