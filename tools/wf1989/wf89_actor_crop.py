#!/usr/bin/env python3
"""Review-only original sprite crop gate, no invented artwork, timing or collision."""
from pathlib import Path
from PIL import Image
import argparse,hashlib,json,shutil,tempfile
ROSTER={'Hulk Hogan','Andre the Giant'}
def compose(spec,root,out):
    data=json.loads(spec.read_text());actors=data.get('actors')
    if data.get('source')!='Superstars 1989 decoded original sprite-RAM frame' or not isinstance(actors,list) or len(actors)!=2 or {a.get('name') for a in actors}!=ROSTER:
        raise ValueError("two independent original source identities required")
    if out.exists():raise ValueError('output exists')
    checked=[];result=[]
    for a in actors:
        if a.get('reviewed_source_bbox') is not True:raise ValueError('original source review required')
        rel=a.get('image')
        if not isinstance(rel,str):raise ValueError('image name required')
        src=(root/rel).resolve()
        if not src.is_relative_to(root.resolve()) or not src.is_file():raise ValueError('source path invalid')
        if hashlib.sha256(src.read_bytes()).hexdigest()!=a.get('source_sha256'):raise ValueError('source digest drift')
        with Image.open(src) as im:
            if im.mode!='RGBA' or im.size!=(256,240):raise ValueError('original compositor frame must be RGBA 256x240')
            box=a.get('bbox')
            if not isinstance(box,list) or len(box)!=4 or not all(type(x)==int for x in box):raise ValueError('reviewed bounds missing')
            x,y,r,b=box
            if not (0<=x<r<=256 and 0<=y<b<=240):raise ValueError('invalid bounds')
            cut=im.crop((x,y,r,b))
        if not cut.getchannel('A').getbbox():raise ValueError('empty source')
        name='andre' if a['name']=='Andre the Giant' else 'hogan'
        fn=name+'_authentic_source_pose.png'
        checked.append((fn,cut))
        result.append({'name':a['name'],'source_sha256':a['source_sha256'],'source_roi':box,
                       'original_rgba_sha256':hashlib.sha256(cut.tobytes()).hexdigest(),
                       'native_collision_approved':False,'native_wrestler_playable':False})
    out.parent.mkdir(parents=True,exist_ok=True)
    tmp=Path(tempfile.mkdtemp(prefix='.wf89-review-',dir=out.parent))
    try:
        for fn,image in checked:image.save(tmp/fn)
        (tmp/'source_crop_manifest.json').write_text(json.dumps({'actors':result,'native_wrestlers_integrated':0},indent=2)+'\n')
        tmp.rename(out)
    except Exception:
        shutil.rmtree(tmp,ignore_errors=True);raise
    return result
if __name__=='__main__':
    p=argparse.ArgumentParser()
    for arg in ('spec','root','out'):p.add_argument('--'+arg,type=Path,required=True)
    a=p.parse_args()
    print(json.dumps(compose(a.spec,a.root,a.out),indent=2))
