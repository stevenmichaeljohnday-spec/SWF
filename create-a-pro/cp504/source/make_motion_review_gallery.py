#!/usr/bin/env python3
"""CP504 QA preview; original RetroMania pixels only, nearest-neighbor preview scaling."""
import argparse,csv,collections,hashlib,subprocess,tempfile
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
p=argparse.ArgumentParser();p.add_argument('--donor',required=True,type=Path);p.add_argument('--decoder',required=True,type=Path);p.add_argument('--source-frames',required=True,type=Path);p.add_argument('--frame-qa',required=True,type=Path);p.add_argument('--candidate-qa',required=True,type=Path);p.add_argument('--atlases',required=True,type=Path);p.add_argument('--out',required=True,type=Path);a=p.parse_args()
frames={(int(f['candidate_index']),f['role_name_hint'],int(f['ordinal'])):f for f in csv.DictReader(a.source_frames.open())}
quality=list(csv.DictReader(a.frame_qa.open()));candidates={int(x['candidate_index']):x for x in csv.DictReader(a.candidate_qa.open())}
textures={int(x['texture_id']):x for x in csv.DictReader(a.atlases.open())}
selected=[];used=set()
for item in sorted(quality,key=lambda x:-int(x['bbox_center_jump_millipixels'])):
    if int(item['bbox_center_jump_millipixels'])<35000:break
    idx=int(item['candidate_index']);stem=candidates[idx]['move_stem'];ordn=int(item['ordinal'])
    if stem in used or ordn<1:continue
    selected.append(item);used.add(stem)
    if len(selected)==6:break
assert len(selected)==6
font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',16)
small=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',12)
img=Image.new('RGB',(760,6*328+44),(248,248,248));draw=ImageDraw.Draw(img)
draw.text((12,10),'CP504 • Original-source ordinal pose changes • REVIEW, not errors',fill=(20,20,20),font=font)
decoded={}
with tempfile.TemporaryDirectory() as folder:
    for rownum,entry in enumerate(selected):
        idx=int(entry['candidate_index']);role=entry['stream'];ordn=int(entry['ordinal']);rec=candidates[idx];source=[]
        for n in (ordn-1,ordn):
            f=frames[idx,role,n];texture=textures[int(f['texture_id'])];tid=int(f['texture_id'])
            if tid not in decoded:
                file=a.donor/texture['original_file'];assert hashlib.sha256(file.read_bytes()).hexdigest()==texture['sha256']
                out=Path(folder)/f'{tid}.rgba';proc=subprocess.run([str(a.decoder),str(file),str(out)],capture_output=True)
                if proc.returncode:raise RuntimeError(proc.stderr)
                bank=Image.frombytes('RGBA',(int(texture['width']),int(texture['height'])),out.read_bytes())
                decoded[tid]=bank
            bank=decoded[tid]
            x,y,w,h,ox,oy=(int(f[k]) for k in ('source_x','source_y','source_w','source_h','offset_x','offset_y'))
            tile=bank.crop((x,y,x+w,y+h));canvas=Image.new('RGBA',(140,140));canvas.paste(tile,(ox,oy))
            assert hashlib.sha256(canvas.tobytes()).hexdigest()==f['rgba_canvas_sha256']
            source.append(canvas)
        y0=44+328*rownum
        draw.text((12,y0+6),f"{rec['actor_group']}  •  {rec['move_stem']}  •  {role}",fill=(15,15,15),font=font)
        for which,canvas in enumerate(source):
            base=Image.new('RGBA',(140,140),(235,235,235,255));base.alpha_composite(canvas);large=base.resize((280,280),Image.Resampling.NEAREST).convert('RGB')
            x0=12+which*362;img.paste(large,(x0,y0+36))
            draw.rectangle((x0,y0+36,x0+279,y0+315),outline=(70,70,70))
            draw.text((x0+6,y0+319),f"Original frame {ordn-1+which}",fill=(30,30,30),font=small)
        draw.text((610,y0+150),f"Shift:\n{int(entry['bbox_center_jump_millipixels'])/1000:.1f}px",fill=(30,30,30),font=small)
        for source_im in source:source_im.close()
    for bank in decoded.values():bank.close()
a.out.parent.mkdir(parents=True,exist_ok=True);img.save(a.out,optimize=True)
print(f'SWF_CP504_ORIGINAL_SOURCE_REVIEW_GALLERY_PASS examples={len(selected)} decoded_atlases={len(decoded)}')
