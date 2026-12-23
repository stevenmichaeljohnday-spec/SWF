#!/usr/bin/env python3
"""CP443: wholesale 2012 SML animation-table -> native source-clip database.

Runs exclusively against user-supplied 2012 source archives. Keeps native 1991
move IDs separate, preserves original sequence order, authored offsets and
opposing animation relationships, and never invents donor frame duration.
"""
from __future__ import annotations
import argparse
from collections import Counter
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import zipfile

PREFIX='Payload/WrestleFest Premium.app/'
ANIM_PATH=PREFIX+'Data/AnimationTable/WrestlerAT.sml'
ACTOR_REGEX=re.compile(r'^Payload/WrestleFest Premium\.app/Sprites/Character/(\d{2}_[^/]+)/wrestler\.zip$')
SPRITE_REGEX=re.compile(r'^Payload/WrestleFest Premium\.app/Data/Wrestler/(\d{2}_[^/]+)/wrestlerData\.sml$')
FRAME_COUNT_LIMIT=24
MAX_SPRITE_IDS=4096
MAGIC=b'SWF43ANI'
VERSION=2
ANIM_PACK='<I64sI24hi4fHH'
SPRITE_PACK='<16sffHHI'
assert struct.calcsize(ANIM_PACK)==144
assert struct.calcsize(SPRITE_PACK)==32


def sha(payload:bytes)->str:
    return hashlib.sha256(payload).hexdigest()


def blocks(s:str):
    match=re.search(r'<ARRAY\|\w+>\s*(\d+)',s)
    if not match: raise ValueError('missing SML array')
    declared=int(match.group(1))
    content=re.findall(r'(?m)^\s*\{\s*\n(.*?)\n\s*\}',s,re.S)
    if len(content)!=declared: raise ValueError('SML declared count differs from records')
    return content


def field(record:str,tag:str,kind:str='integer'):
    pat=r'(?m)^\s*<[^>]*\|'+re.escape(tag)+r'>\s*([^\n]+)'
    match=re.search(pat,record)
    if match is None: raise ValueError('missing '+tag)
    val=match.group(1).strip()
    if kind=='integer':return int(val)
    if kind=='float':return float(val)
    if kind=='str':
        if not (val.startswith('"') and val.endswith('"')):raise ValueError('invalid string '+tag)
        return val[1:-1]
    if kind=='array':return tuple(map(int,val.split()))
    raise ValueError('bad field kind')


def animations(source:bytes):
    raw=source.decode('utf-8')
    rows=[]
    for rec in blocks(raw):
        id=field(rec,'ID')
        name=field(rec,'AnimName','str')
        n=field(rec,'FrameCount')
        values=field(rec,'FrameArray','array')
        opposed=field(rec,'OpposingAnim')
        if id!=len(rows) or not (0<n<=24) or len(values)!=24 or any(x<-1 or x>32767 for x in values):
            raise ValueError('untrusted animation ID/count/frame table')
        if any(x<0 for x in values[:n]):
            raise ValueError('animation references a missing frame inside frame count')
        if not name or len(name.encode('utf-8'))>=64:raise ValueError('invalid animation name')
        row={'id':id,'name':name,'frame_count':n,'frames':values[:n],'raw_frame_array':values,
             'opposing_animation':opposed,
             'x_offset':field(rec,'xOffset','float'),
             'facing':field(rec,'Facing','float'),
             'opposing_facing':field(rec,'OpposingFacing','float'),
             'bottom_layer':field(rec,'BottomLayerPrority'),
             'upper_layer':field(rec,'UpperLayerPrority'),
             'hurt_timing':field(rec,'HurtTimming','float')}
        if not (0<=row['bottom_layer']<=65535 and 0<=row['upper_layer']<=65535):
            raise ValueError('invalid layer priority')
        rows.append(row)
    for r in rows:
        if r['opposing_animation'] < -1 or (r['opposing_animation'] >= len(rows) and r['opposing_animation'] not in (1000,1001,1002)):
            raise ValueError('unsupported external opponent token')
    return rows


def sprites(source:bytes):
    result=[]
    for rec in blocks(source.decode('utf-8')):
        index=field(rec,'id')
        name=field(rec,'name','str')
        if index!=len(result) or not name or len(result)>=MAX_SPRITE_IDS:
            raise ValueError('invalid/reordered wrestlerData sprite entry')
        if '/' in name or '\\' in name or name.startswith('.') or not name.lower().endswith('.sst'):
            raise ValueError('unsafe sprite source filename')
        result.append({'id':index,'file':name,
            'x':field(rec,'xoffset','float'),
            'y':field(rec,'yoffset','float')})
    return result


def scan(parts:list[Path]):
    table=None; data={}; packages={}; hashes={}
    for part in parts:
        with zipfile.ZipFile(part) as z:
            for name in sorted(z.namelist()):
                if name==ANIM_PATH:
                    if table is not None:raise ValueError('duplicate original animation table')
                    table=z.read(name)
                m=SPRITE_REGEX.fullmatch(name)
                if m:
                    if m[1] in data:raise ValueError('duplicate actor sprite table')
                    data[m[1]]=z.read(name)
                m=ACTOR_REGEX.fullmatch(name)
                if m:
                    if m[1] in packages:raise ValueError('duplicate actor archive')
                    packages[m[1]]=(part.name,name)
                    hashes[m[1]]=sha(z.read(name))
    if table is None or not data or data.keys()!=packages.keys():
        raise ValueError('incomplete data or source sprite archives')
    return table,data,packages,hashes


def collect(parts:list[Path],frame_index:Path):
    table,data,packages,hashes=scan(parts)
    anim=animations(table)
    rows=json.loads(frame_index.read_text())
    per_actor={}
    for r in rows:
        per_actor.setdefault(r['actor'],{})[r['asset'].casefold()]=r
    actors=[];mapped=0
    for source_name in sorted(data):
        actor=re.sub(r'^\d{2}_','',source_name)
        source_sprites=sprites(data[source_name])
        assets=per_actor.get(actor)
        if not assets:raise ValueError('missing CP442 actor '+actor)
        if len(assets)!=len(set(x['file'].casefold() for x in source_sprites)):
            raise ValueError('not all author-assigned sprites in source index for '+actor)
        result=[]
        for source in source_sprites:
            row=assets.get(source['file'].casefold())
            if not row or row['actor']!=actor or row['scale_percent']!=41:
                raise ValueError('sprite binding missing/incorrect for '+actor+'/'+source['file'])
            staged=row['staged_dimensions']
            if len(staged)!=2 or not all(0<int(n)<=65535 for n in staged):
                raise ValueError('invalid frame dimensions')
            key=sha((actor+'\0'+source['file']).encode('utf-8'))[:16]
            if row['private_frame_path']!='private-wf2012/frames/'+key+'.png':
                raise ValueError('CP442 sprite identity mismatch')
            result.append({'file':source['file'],'key':key,'x':source['x'],'y':source['y'],
                           'width':staged[0],'height':staged[1],
                           'is_placeholder':source['file'].casefold()=='none_sprite.sst'})
        if not all(len(result)>p for a in anim for p in a['frames']):
            raise ValueError('animation references unavailable sprite id '+actor)
        actors.append({'name':actor,'source_actor_folder':source_name,
            'source_sprite_table_sha256':sha(data[source_name]),
            'source_sprite_archive_sha256':hashes[source_name],
            'frames':result})
        mapped+=sum(a['frame_count'] for a in anim)
    if len(anim)!=269 or len(actors)!=38 or mapped!=101422:
        raise ValueError('source inventory count changed unexpectedly')
    return anim,actors,sha(table)


def packed(anim,actors):
    n_sprite=len(actors[0]['frames'])
    if any(len(a['frames'])!=n_sprite for a in actors):
        raise ValueError('per-wrestler source table sizes inconsistent')
    raw=io.BytesIO()
    raw.write(struct.pack('<8sIIII',MAGIC,VERSION,len(actors),len(anim),n_sprite))
    for row in anim:
        seq=list(row['raw_frame_array'])
        raw.write(struct.pack(ANIM_PACK,row['id'],row['name'].encode('utf-8'),row['frame_count'],
            *seq,row['opposing_animation'],row['x_offset'],row['facing'],row['opposing_facing'],
            row['hurt_timing'],row['bottom_layer'],row['upper_layer']))
    for actor in actors:
        name=actor['name'].encode('utf-8')
        if len(name)>=64:raise ValueError('long actor name')
        raw.write(struct.pack('<64s',name))
        for src in actor['frames']:
            raw.write(struct.pack(SPRITE_PACK,src['key'].encode('ascii'),src['x'],src['y'],
                src['width'],src['height'],1 if src['is_placeholder'] else 0))
    return raw.getvalue()


def stage(parts,frame_index,dst):
    anim,actors,table_hash=collect(parts,frame_index)
    dst.mkdir(parents=True,exist_ok=True)
    binary=packed(anim,actors)
    (dst/'wf2012_source_animations.bin').write_bytes(binary)
    (dst/'wf2012_source_animations.json').write_text(json.dumps({
        'schema':'swf.cp443.source-animations.v1',
        'source_data':'owned original 2012 WrestlerAT.sml and wrestlerData.sml',
        'source_animation_sha256':table_hash,
        'animations':anim,
        'actors':[{k:v for k,v in a.items() if k!='frames'} for a in actors],
        'timing_interpretation':'authored sample ordinal only; no inferred FPS or native frame rate',
        'all_38_actor_sprites_resolve':True,
        'native_move_crosswalk_certified':False,
        'playable_native':False},indent=2)+'\n')
    (dst/'wf2012_actors_source_frames.json').write_text(json.dumps({
        'schema':'swf.cp443.38-source-sprite-table.v1',
        'actors':actors},separators=(',',':'))+'\n')
    paired=sum(a['opposing_animation']>=0 for a in anim)
    drawable_positions=sum(sum(not actors_row['frames'][k]['is_placeholder'] for k in c['frames'])
                          for actors_row in actors for c in anim)
    drawable_actor_clips=sum(all(not actors_row['frames'][k]['is_placeholder'] for k in c['frames'])
                             for actors_row in actors for c in anim)
    timings=sum(a['hurt_timing']>=0 for a in anim)
    stats={'schema':'swf.cp443.verified-source-animation-summary.v1','actors':len(actors),
           'original_shared_animations':len(anim),'authored_frames_per_actor':sum(a['frame_count'] for a in anim),
           'frame_position_bindings':sum(a['frame_count'] for a in anim)*len(actors),
           'non_placeholder_frame_positions':drawable_positions,
           'placeholder_frame_positions':sum(a['frame_count'] for a in anim)*len(actors)-drawable_positions,
           'actor_clip_combinations_without_placeholders':drawable_actor_clips,
           'actor_clip_combinations_total':len(actors)*len(anim),
           'sprite_table_entries_per_actor':len(actors[0]['frames']),
           'source_opposing_nonnegative_tokens':paired,
           'source_opposing_inrange':sum(0<=a['opposing_animation']<len(anim) for a in anim),
           'source_external_opponent_tokens':sorted({a['opposing_animation'] for a in anim if a['opposing_animation']>=len(anim)}),
           'nonnegative_hurt_timing_parameters':timings,
           'binary_bytes':len(binary),'binary_sha256':sha(binary),
           'original_animation_table_sha256':table_hash,
           'native_move_crosswalk_certified':False,
           'real_native_visual_gameplay_signoff':False}
    (dst/'CP443_SOURCE_STATS.json').write_text(json.dumps(stats,indent=2)+'\n')
    return stats


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--part',type=Path,action='append',required=True)
    p.add_argument('--frame-index',type=Path,required=True)
    p.add_argument('--out',type=Path,required=True)
    args=p.parse_args()
    print(json.dumps(stage(args.part,args.frame_index,args.out),indent=2))
if __name__=='__main__':main()
