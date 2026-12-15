#!/usr/bin/env python3
"""Verified WWF Superstars original composite -> native WrestleFest ART package.
Requires reviewed original frames, palettes and portraits. Never invents art.
Artwork packages are NOT gameplay-ready native wrestler certifications.
"""
from __future__ import annotations
import argparse,hashlib,json,shutil,tempfile
from collections import Counter
from pathlib import Path
from PIL import Image

TILE=16
MAX_TILES=8192
class InvalidArtwork(ValueError): pass

def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def safe(root,name):
    if not isinstance(name,str) or not name or Path(name).is_absolute():raise InvalidArtwork('source file missing')
    path=(root/name).resolve()
    if not path.is_relative_to(root.resolve()) or not path.is_file():raise InvalidArtwork('unavailable/outside source: '+name)
    return path
def checked(root,item):
    path=safe(root,item['file'])
    if digest(path)!=item.get('sha256'):raise InvalidArtwork('source SHA mismatch: '+str(path))
    return path
def xbgr(pixel):
    r,g,b,a=pixel
    if a!=255 or r%17 or g%17 or b%17:raise InvalidArtwork('non-original 4-bit colour; refuse quantization')
    return ((b//17)<<8)|((g//17)<<4)|(r//17)
def header(m):
    if m.get('game')!='WWF Superstars (1989)' or m.get('approval')!='reviewed_original_source' or m.get('capture_provenance')!='original_technos_frame_capture':raise InvalidArtwork('source provenance not reviewed')
    if not isinstance(m.get('review_note'),str) or len(m['review_note'])<12:raise InvalidArtwork('document source review')
    if m.get('body_class') not in ('giant','standard','special'):raise InvalidArtwork('body class missing')
    if m.get('name')=='Andre the Giant' and m['body_class']!='giant':raise InvalidArtwork('Andre must retain giant body class')
    slot=m.get('native_slot')
    if type(slot)!=int or slot<12 or slot>=64:raise InvalidArtwork('unallocated native id')
    size=m.get('collision_size')
    if m.get('collision_approved') is not True or not isinstance(size,list) or len(size)!=2 or any(type(v)!=int or v<=0 or v>256 for v in size):raise InvalidArtwork('unapproved natural body dimensions')
    frames=m.get('poses')
    if not isinstance(frames,list) or not 1<=len(frames)<=1024:raise InvalidArtwork('missing native poses')
    return slot
def source_frames(m,root):
    ids=set();colors=set();verified=[]
    for row in m['poses']:
        pose=row.get('pose')
        if type(pose)!=int or pose<0 or pose>=1024 or pose in ids:raise InvalidArtwork('invalid/duplicate pose')
        ids.add(pose)
        if row.get('actor_name')!=m['name'] or row.get('pose_reviewed') is not True:raise InvalidArtwork('unassigned actor sprite composition')
        path=checked(root,{'file':row.get('image'),'sha256':row.get('sha256')})
        with Image.open(path) as src:
            if src.mode!='RGBA' or src.size!=(256,240):raise InvalidArtwork('source composite must be original RGBA 256x240')
            image=src.copy()
        box=row.get('bbox');origin=row.get('origin')
        if not isinstance(box,list) or len(box)!=4 or any(type(v)!=int for v in box):raise InvalidArtwork('source rectangle needed')
        x0,y0,x1,y1=box
        if not (0<=x0<x1<=256 and 0<=y0<y1<=240):raise InvalidArtwork('invalid source rectangle')
        if not isinstance(origin,list) or len(origin)!=2 or any(type(v)!=int for v in origin) or not (x0<=origin[0]<x1 and y0<=origin[1]<=y1):raise InvalidArtwork('original sprite anchor missing')
        cut=image.crop(tuple(box))
        if cut.getchannel('A').getbbox() is None:raise InvalidArtwork('empty actor crop')
        for rgba in Counter(cut.getdata()):
            if rgba[3] not in (0,255):raise InvalidArtwork('unexpected translucent pixel')
            if rgba[3]:colors.add(xbgr(rgba))
        verified.append((pose,row,cut,box,origin))
    if not 1<=len(colors)<=15:raise InvalidArtwork('source needs >15 unique opaque colours; reject lossy native palette')
    return sorted(verified),sorted(colors)
def portrait(m,root,kind):
    item=m.get(kind)
    if not isinstance(item,dict) or item.get('identity')!=m.get('name') or item.get('reviewed') is not True:raise InvalidArtwork('independent '+kind+' identity/approval required')
    path=checked(root,item)
    with Image.open(path) as im:
        if im.mode not in ('RGBA','P') or not (1<=im.width<=512 and 1<=im.height<=512):raise InvalidArtwork('portrait image incompatible')
        im.verify()
    return path
def build(manifest,root,out):
    m=json.loads(manifest.read_text());slot=header(m)
    frames,colors=source_frames(m,root)
    portraits={p:portrait(m,root,p) for p in ('select','hud')}
    if out.exists():raise InvalidArtwork('output exists; refuse overwrite')
    pens=[0]+colors+[0]*(15-len(colors))
    lookup={v:i+1 for i,v in enumerate(colors)}
    tiles=[];poses={}
    base=0x10000+(slot-12)*0x6000 if slot<44 else 0xEC000+(slot-44)*0x6000
    for pose,row,cut,box,origin in frames:
        records=[]
        for yy in range(0,cut.height,TILE):
            for xx in range(0,cut.width,TILE):
                sub=cut.crop((xx,yy,min(xx+16,cut.width),min(yy+16,cut.height)))
                if sub.getchannel('A').getbbox() is None:continue
                data=[0]*256
                for y in range(sub.height):
                    for x in range(sub.width):
                        v=sub.getpixel((x,y))
                        if v[3]:data[y*16+x]=lookup[xbgr(v)]
                if len(tiles)>=MAX_TILES:raise InvalidArtwork('native actor tile budget exceeded')
                tid=base+len(tiles)
                tiles.append((tid,data))
                records.append({'tile':tid,'x':box[0]+xx-origin[0],'y':box[1]+yy-origin[1],
                                'flipx':0,'flipy':0,'chain':0,'pal':1})
        if not records:raise InvalidArtwork('empty source frame')
        poses[str(pose)]={'own':records}
    sheet=Image.new('P',(256,((len(tiles)+15)//16)*16),0)
    pal=[]
    for w in pens:pal.extend(((w&15)*17,((w>>4)&15)*17,((w>>8)&15)*17))
    sheet.putpalette(pal+[0]*(768-len(pal)))
    for i,(_,data) in enumerate(tiles):
        patch=Image.new('P',(16,16));patch.putdata(data)
        sheet.paste(patch,((i%16)*16,(i//16)*16))
    out.parent.mkdir(parents=True,exist_ok=True)
    tmp=Path(tempfile.mkdtemp(prefix='.wf89-native-',dir=out.parent))
    try:
        part=tmp/'wrestlers'/f'{slot:02}';part.mkdir(parents=True)
        sheet.save(part/'sheet.png')
        (part/'tiles.json').write_text(json.dumps({'count':len(tiles),'tiles':[i for i,_ in tiles]})+'\n')
        (part/'poses.json').write_text(json.dumps({'poses':poses},separators=(',',':'))+'\n')
        (part/'palette.json').write_text(json.dumps({'pens':pens})+'\n')
        for name,path in portraits.items():
            folder=tmp/name;folder.mkdir()
            shutil.copy2(path,folder/f'{slot:02}.png')
        report={'actor':m['name'],'slot':slot,'body_class':m['body_class'],
          'reviewed_collision_size':m['collision_size'],'source_frames':len(frames),
          'native_pose_count':len(poses),'native_tiles':len(tiles),'original_colors':len(colors),
          'source_sha256':[f['sha256'] for _,f,_,_,_ in frames],
          'select_sha256':digest(portraits['select']),'hud_sha256':digest(portraits['hud']),
          'source_scale':'1:1 unresized 1989 pixels','native_gameplay_certified':False}
        (tmp/'source_evidence.json').write_text(json.dumps(report,indent=2)+'\n')
        tmp.rename(out)
        return report
    except Exception:
        shutil.rmtree(tmp,ignore_errors=True);raise

def main():
    p=argparse.ArgumentParser()
    for k in ('manifest','source-root','out'):p.add_argument('--'+k,required=True,type=Path)
    a=p.parse_args()
    print(json.dumps(build(a.manifest,a.source_root,a.out),indent=2))
if __name__=='__main__':main()
