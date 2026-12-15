#!/usr/bin/env python3
"""Pixel-exact donor proof: compose original frame crops, never regenerate images."""
from pathlib import Path
from PIL import Image,ImageDraw
import csv,subprocess,struct,zipfile,tempfile,hashlib
BASE=Path(__file__).resolve().parents[1];P=BASE/'private';E=BASE/'evidence';PRE=BASE/'previews'
sprite_path=(BASE.parent/'swf_cp481/evidence/retromania_sprite_definitions.csv')
if not sprite_path.exists():sprite_path=E/'CP481_source_sprite_definitions.csv'
SPR=list(csv.DictReader(sprite_path.open()))
frame_path=BASE.parent/'swf_cp481/evidence/retromania_all_frames.csv'
if not frame_path.exists():frame_path=E/'CP481_source_frame_crosswalk.csv'
FRAME=list(csv.DictReader(frame_path.open()))
F={(x['sprite_id'],int(x['ordinal'])):x for x in FRAME}
T=list(csv.DictReader((E/'retro_texture_atlas_bank.csv').open()))
texture={int(x['texture_id']):x for x in T}
W=list(csv.DictReader((E/'retro_wrestler_groups.csv').open()))
A=list(csv.DictReader((E/'retro_arena_library.csv').open()))
probe=BASE/'evidence/swf482_decode'
if not probe.exists():probe=BASE.parent/'swf_cp481/evidence/swf481_decode'
measure=[]
with tempfile.TemporaryDirectory(prefix='cp482_') as tmp:
 tmp=Path(tmp)
 def atlas_for(frame):
  a=texture[int(frame['texture_id'])];src=P/a['original_file'];assert src.is_file(),a
  target=tmp/'decoded.rgba'
  run=subprocess.run([str(probe),str(src),str(target)],capture_output=True,text=True)
  assert run.returncode==0,(src,run.stderr)
  width,height=int(a['width']),int(a['height'])
  data=target.read_bytes();assert len(data)==width*height*4
  target.unlink()
  return Image.frombytes('RGBA',(width,height),data)
 def compose(frame):
  atlas=atlas_for(frame)
  x,y,w,h,ox,oy,cw,ch=map(int,[frame[k] for k in ('source_x','source_y','source_w','source_h','offset_x','offset_y','canvas_w','canvas_h')])
  canvas=Image.new('RGBA',(cw,ch),(0,0,0,0));canvas.alpha_composite(atlas.crop((x,y,x+w,y+h)),(ox,oy));atlas.close()
  return canvas
 def checker(size):
  im=Image.new('RGBA',size,(235,235,235,255));d=ImageDraw.Draw(im)
  for y in range(0,size[1],14):
   for x in range(0,size[0],14):
    if (x//14+y//14)%2:d.rectangle((x,y,x+13,y+13),fill=(212,212,212,255))
  return im
 cards=[]
 for r in W:
  g=r['character_group'];choices=[x for x in SPR if x['texture_group']==g and x['sprite_name'].lower().endswith('idle') and 'kendo' not in x['sprite_name'].lower()]
  if not choices:choices=[x for x in SPR if x['texture_group']==g and 'idle' in x['sprite_name'].lower()]
  assert choices,g
  sprite=choices[0];frame=F[(sprite['sprite_id'],0)];assert frame['group_name']==g
  im=compose(frame);bbox=im.getchannel('A').getbbox();assert bbox,g
  display=checker(im.size);display.alpha_composite(im)
  (PRE/f'{g}_idle_original.png').parent.mkdir(exist_ok=True)
  im.save(PRE/f'{g}_idle_original.png')
  measure.append([g,sprite['sprite_id'],sprite['sprite_name'],int(frame['texture_id']),im.width,im.height,*bbox,bbox[2]-bbox[0],bbox[3]-bbox[1],'source_pixels_only'])
  cards.append((g,display.convert('RGB')))
  im.close();display.close()
 with (E/'retro_wrestler_idle_source_geometry.csv').open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['group','source_sprite_id','source_sprite_name','texture_id','canvas_w','canvas_h','bbox_left','bbox_top','bbox_right','bbox_bottom','body_w','body_h','status']);w.writerows(measure)
 cw=210;ch=200;sheet=Image.new('RGB',(5*cw,5*ch),(246,246,246));d=ImageDraw.Draw(sheet)
 for i,(group,img) in enumerate(cards):
  x=i%5*cw;y=i//5*ch
  sheet.paste(img,(x+(cw-img.width)//2,y+5))
  d.text((x+8,y+162),group[:24],fill=(22,22,22))
  d.text((x+8,y+180),'SOURCE  |  ORIGINAL',fill=(80,80,80))
 sheet.save(PRE/'retro_all_25_wrestlers_original_idle_contact.png')
 # CP475 body geometry links for three preapproved characters; preview comparison only.
 targets={x['name']:x for x in csv.DictReader((E/'CP475_approved_geometry.csv').open())}
 reference=[('machoman','Randy Savage'),('hawk_sprites','Hawk'),('animal_sprites','Animal')]
 with (E/'retro_cp475_conversion_calibration.csv').open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['retro_group','cp475_wrestler','source_idle_body_w','source_idle_body_h','approved_target_w','approved_target_h','provisional_scale_x','provisional_scale_y','status'])
  for group,name in reference:
   bbox=next(x for x in measure if x[0]==group); t=targets[name]
   w.writerow([group,name,bbox[-3],bbox[-2],t['target_w'],t['target_h'],round(int(t['target_w'])/bbox[-3],6),round(int(t['target_h'])/bbox[-2],6),'measurement_only_treatment_unapproved'])
 # Arena sample thumbnails: source atlas pages, not assembled scenes.
 groups=[r['group_name'] for r in A if r['external_texture_pages']!='0']
 selections=groups[:24]
 aw,ah=220,180;cols=4;rows=(len(selections)+3)//4
 sheet=Image.new('RGB',(cols*aw,rows*ah),(245,245,245));d=ImageDraw.Draw(sheet)
 for i,g in enumerate(selections):
  r=next(a for a in T if a['group_name']==g and a['original_file'])
  src=P/r['original_file'];res=tmp/'arena.rgba'
  run=subprocess.run([str(probe),str(src),str(res)],capture_output=True,text=True)
  assert run.returncode==0,(src,run.stderr)
  data=res.read_bytes();res.unlink();im=Image.frombytes('RGBA',(int(r['width']),int(r['height'])),data)
  im.thumbnail((aw-20,ah-38),Image.Resampling.NEAREST)
  x=i%cols*aw;y=i//cols*ah
  canvas=Image.new('RGB',im.size,(235,235,235));canvas.paste(im,mask=im.getchannel('A'))
  sheet.paste(canvas,(x+(aw-im.width)//2,y+2))
  d.text((x+6,y+ah-28),g[:29],fill=(30,30,30))
  d.text((x+6,y+ah-14),'ORIGINAL ATLAS',fill=(95,95,95))
  im.close()
 sheet.save(PRE/'retro_arena_original_atlas_contact.png')
 print('wrestler_idle_proofs',len(cards),'arena_atlas_thumbnails',len(selections))
