#!/usr/bin/env python3
"""Synthetic regression: validates the actual source-to-native exporter, not authentic art."""
import hashlib,json,tempfile
from pathlib import Path
from PIL import Image
from wf89_native_pack import build,InvalidArtwork
from wf89_batch_native_pack import build_all,ROSTER

def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def make(root,k,name):
    im=Image.new('RGBA',(256,240),(0,0,0,0))
    for y in range(101,136):
        for x in range(80,108):
            if (x+y)%3:
                im.putpixel((x,y),(17*(k+1),34,51,255))
    pic=root/f'p{k}.png';im.save(pic)
    select=root/f's{k}.png';Image.new('RGBA',(80,80),(17,34,51,255)).save(select)
    hud=root/f'h{k}.png';Image.new('RGBA',(64,64),(34,51,68,255)).save(hud)
    m={'game':'WWF Superstars (1989)','approval':'reviewed_original_source',
       'capture_provenance':'original_technos_frame_capture',
       'review_note':'SYNTHETIC CI FIXTURE for strict source artwork pipeline verification',
       'native_slot':44+k,'name':name,
       'body_class':'giant' if name=='Andre the Giant' else 'standard',
       'collision_approved':True,'collision_size':[85,120] if name=='Andre the Giant' else [43,86],
       'poses':[{'pose':3,'actor_name':name,'pose_reviewed':True,
                 'image':pic.name,'sha256':digest(pic),'bbox':[78,95,111,141],
                 'origin':[92,138]}],
       'select':{'file':select.name,'sha256':digest(select),'identity':name,'reviewed':True},
       'hud':{'file':hud.name,'sha256':digest(hud),'identity':name,'reviewed':True}}
    path=root/f'actor{k}.json';path.write_text(json.dumps(m))
    return m,path
def reject(path,root,out):
    try:build(path,root,out)
    except InvalidArtwork:return
    raise AssertionError('invalid source passed an evidence gate')
def run():
    with tempfile.TemporaryDirectory() as td:
        root=Path(td)
        pairs=[make(root,k,name) for k,name in enumerate(ROSTER)]
        rows=[{'manifest':p.name} for m,p in pairs]
        index=root/'all.json';index.write_text(json.dumps({'actors':rows}))
        m,mp=pairs[7]
        report=build(mp,root,root/'single')
        assert report['body_class']=='giant' and report['native_gameplay_certified'] is False
        src=json.loads((root/'single'/'wrestlers'/'51'/'poses.json').read_text())
        tiles=json.loads((root/'single'/'wrestlers'/'51'/'tiles.json').read_text())['tiles']
        pal=json.loads((root/'single'/'wrestlers'/'51'/'palette.json').read_text())['pens']
        assert tiles[0]==0xEC000+7*0x6000 and len(tiles)>0
        atlas=Image.open(root/'single'/'wrestlers'/'51'/'sheet.png')
        assert atlas.mode=='P' and atlas.width==256
        original=Image.open(root/'p7.png').convert('RGBA')
        reconstruction=Image.new('RGBA',(256,240),(0,0,0,0))
        for record in src['poses']['3']['own']:
            index_id=tiles.index(record['tile'])
            block=atlas.crop(((index_id%16)*16,(index_id//16)*16,
                              (index_id%16)*16+16,(index_id//16)*16+16))
            rgba=[]
            for i in block.getdata():
                w=pal[i];rgba.append(((w&15)*17,((w>>4)&15)*17,((w>>8)&15)*17,255) if i else (0,0,0,0))
            pixels=Image.new('RGBA',(16,16));pixels.putdata(rgba)
            reconstruction.alpha_composite(pixels,(92+record['x'],138+record['y']))
        assert reconstruction.crop((78,95,111,141)).tobytes()==original.crop((78,95,111,141)).tobytes()
        eight=build_all(index,root,root/'all')
        assert len(eight)==8 and len(list((root/'all'/'wrestlers').iterdir()))==8
        assert len(list((root/'all'/'select').iterdir()))==8
        assert len(list((root/'all'/'hud').iterdir()))==8
        assert all(r['native_gameplay_certified'] is False for r in eight)
        m['body_class']='standard';mp.write_text(json.dumps(m));reject(mp,root,root/'wrongclass')
        m['body_class']='giant';m['hud']['identity']='Randy Savage'
        mp.write_text(json.dumps(m));reject(mp,root,root/'wronghud')
        m['hud']['identity']='Andre the Giant';m['poses'][0]['sha256']='0'*64
        mp.write_text(json.dumps(m));reject(mp,root,root/'tampered')
        m['poses'][0]['sha256']=digest(root/'p7.png')
        m['collision_approved']=False;mp.write_text(json.dumps(m));reject(mp,root,root/'uncertified')
        m['collision_approved']=True;m['approval']='ROM bitplanes only'
        mp.write_text(json.dumps(m));reject(mp,root,root/'raw')
        m['approval']='reviewed_original_source';mp.write_text(json.dumps(m))
        assert not (root/'raw').exists()
        print('CP425_EIGHT_NATIVE_SOURCE_TO_ART_PACKAGES_PIXEL_IDENTICAL_AND_GATED_PASS')
if __name__=='__main__':run()
