#!/usr/bin/env python3
"""Source-only representative visual checks, NOT synchronised move-pair certification."""
import argparse,csv,collections,hashlib,subprocess,tempfile
from pathlib import Path
from PIL import Image,ImageDraw
p=argparse.ArgumentParser();p.add_argument('--frames',type=Path,required=True);p.add_argument('--candidate-summary',type=Path,required=True);p.add_argument('--atlases',type=Path,required=True);p.add_argument('--donor',type=Path,required=True);p.add_argument('--decoder',type=Path,required=True);p.add_argument('--out',type=Path,required=True)
a=p.parse_args();a.out.mkdir(parents=True,exist_ok=True)
F=list(csv.DictReader(a.frames.open(newline='')))
S=list(csv.DictReader(a.candidate_summary.open(newline='')))
T={int(t['texture_id']):t for t in csv.DictReader(a.atlases.open(newline=''))}
G=collections.defaultdict(list)
for s in S:G[s['actor_group']].append(s)
# One verifiable example per original actor group; ranks visible source frames, not move authenticity.
def rank(s):
 stem=s['move_stem'].lower(); recognised=any(x in stem for x in ('suplex','slam','powerbomb','backbreaker','bearhug','ddt','aeroplane','cage'))
 return (int(recognised),min(int(s['in_visible_frames']),int(s['out_visible_frames'])),int(s['in_frames'])+int(s['out_frames']),-int(s['candidate_index']))
selected=sorted((max(v,key=rank) for v in G.values()),key=lambda s:s['actor_group'])
assert len(selected)==25
keyframes=collections.defaultdict(list)
for f in F:
 idx=int(f['candidate_index'])
 if idx not in {int(s['candidate_index']) for s in selected}:continue
 key=(idx,f['role_name_hint']);keyframes[key].append(f)
for v in keyframes.values():v.sort(key=lambda x:int(x['ordinal']))
required=collections.defaultdict(list)
examples=[]
for s in selected:
 idx=int(s['candidate_index']);d={}
 for role in ['in','counterpart']:
  frames=keyframes[(idx,role)]; assert frames
  inds=list(dict.fromkeys([0,len(frames)//2,len(frames)-1]))
  # 3 columns always; 1 or 2-frame lists intentionally use repeated source poses in preview only.
  while len(inds)<3:inds.append(inds[-1]);inds=inds[:3]
  for phase,ind in enumerate(inds):
   r=frames[ind];required[int(r['texture_id'])].append((idx,role,phase,r))
  d[role]=[frames[i]['ordinal'] for i in inds]
 examples.append((s,d))
previews={}
with tempfile.TemporaryDirectory(prefix='swf_cp503_gallery_') as temp:
 tmp=Path(temp)
 for tid,l in sorted(required.items()):
  t=T[tid];src=a.donor/t['original_file'];rgba=tmp/'atlas.rgba'
  proc=subprocess.run([str(a.decoder),str(src),str(rgba)],capture_output=True,text=True);assert proc.returncode==0,proc.stderr
  im=Image.frombytes('RGBA',(int(t['width']),int(t['height'])),rgba.read_bytes());rgba.unlink()
  for idx,role,phase,frame in l:
   x,y,w,h,ox,oy=map(int,(frame[k] for k in ('source_x','source_y','source_w','source_h','offset_x','offset_y')))
   canvas=Image.new('RGBA',(140,140));canvas.paste(im.crop((x,y,x+w,y+h)),(ox,oy))
   assert hashlib.sha256(canvas.tobytes()).hexdigest()==frame['rgba_canvas_sha256'],(idx,role,phase)
   previews[(idx,role,phase)]=canvas
  im.close()
cellw,cellh=515,258
contact=Image.new('RGB',(cellw*5,cellh*5),(244,244,241));draw=ImageDraw.Draw(contact)
for n,(s,ind) in enumerate(examples):
 idx=int(s['candidate_index']);x=n%5*cellw;y=n//5*cellh
 draw.rectangle((x,y,x+cellw-3,y+cellh-3),outline=(174,174,174),width=2)
 draw.text((x+12,y+10),s['actor_group'][:28],fill=(25,25,25));draw.text((x+12,y+30),s['move_stem'][:39],fill=(55,55,55))
 for ri,role in enumerate(('in','counterpart')):
  draw.text((x+8,y+64+ri*89),'IN' if role=='in' else 'MATCH',fill=(80,70,70))
  for phase in range(3):
   src=previews[(idx,role,phase)];thumb=src.resize((82,82),Image.Resampling.NEAREST)
   px=x+88+phase*137;py=y+55+ri*89
   back=Image.new('RGB',(82,82),(231,231,231));back.paste(thumb,mask=thumb.getchannel('A'));contact.paste(back,(px,py))
   draw.text((px+84,py+34),'#'+str(ind[role][phase]),fill=(80,80,80))
   thumb.close();back.close()
 draw.text((x+12,y+239),'SOURCE PIXELS  •  NAME-CANDIDATE ONLY',fill=(95,95,95))
for im in previews.values():im.close()
contact.save(a.out/'CP503_25_wrestler_source_animation_candidates.png',optimize=True)
with (a.out/'gallery_selection.csv').open('w',newline='') as f:
 w=csv.DictWriter(f,fieldnames=['actor_group','candidate_index','move_stem','in_sprite_id','out_sprite_id','in_ordinal_first_mid_last','counterpart_ordinal_first_mid_last','status']);w.writeheader()
 for s,ind in examples:w.writerow({'actor_group':s['actor_group'],'candidate_index':s['candidate_index'],'move_stem':s['move_stem'],'in_sprite_id':s['in_sprite_id'],'out_sprite_id':s['out_sprite_id'],'in_ordinal_first_mid_last':'|'.join(ind['in']),'counterpart_ordinal_first_mid_last':'|'.join(ind['counterpart']),'status':'source_pixels_name_candidate_not_authenticated'})
print('SWF_CP503_GALLERY_SOURCE_PIXEL_PASS groups=25 selected_frames=',len(required),'png=',a.out/'CP503_25_wrestler_source_animation_candidates.png')
