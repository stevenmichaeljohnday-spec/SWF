from PIL import Image,ImageDraw,ImageFont,ImageOps
import zipfile,io,os,shutil,csv,hashlib,json,math
import numpy as np
from pathlib import Path
R=Path('/mnt/data/SWF_CP511_Bulldog_ReferenceLed_V03')
(R/'frames').mkdir(parents=True,exist_ok=True)
(R/'reference').mkdir(exist_ok=True)
(R/'preview').mkdir(exist_ok=True)
(R/'scripts').mkdir(exist_ok=True)
shutil.copyfile('/mnt/data/Bulldog_stance_v4.png',R/'approved_master_bulldog_v4.png')
z=zipfile.ZipFile('/mnt/data/RetroMania_CP510.zip')
MOVES={
 'running_powerslam':('0033_animal_sprites_RunningPowerslam',[('performer',2,list(range(8))),('performer',3,list(range(6))),('recipient',0,list(range(8))),('recipient',1,list(range(6)))]),
 'gorilla_press':('0016_animal_sprites_GorillaPress',[('performer',1,list(range(8))),('recipient',0,list(range(6)))]),
 'delayed_vertical_suplex':('0038_animal_sprites_VerticalSuplex',[('performer',1,list(range(6))),('recipient',0,list(range(6)))]),
 'piledriver':('0076_austin_idol_TombstonePiledriver',[('performer',2,list(range(8))),('performer',3,list(range(3))),('recipient',0,list(range(8))),('recipient',1,list(range(2)))])
}
SOURCE_COLOURS={
(37,38,70):('blue',(30,71,155)),(42,43,67):('blue',(38,91,179)),(20,20,31):('dark',(22,39,89)),(23,23,30):('dark',(30,46,86)),
(75,32,72):('red',(146,24,52)),(82,24,50):('red',(193,39,58)),(82,25,50):('red',(193,39,58)),
(147,14,14):('boot',(228,225,226)),(147,16,16):('boot',(238,231,234)),(235,93,93):('boot',(255,252,254)),(235,96,96):('boot',(254,249,252)),(249,235,237):('boot',(255,255,255)),(242,219,222):('boot',(230,232,235)),
(33,130,33):('hair',(88,49,28)),(132,210,132):('hair',(165,104,59)),(15,25,25):('hair',(52,33,28))}
# The generated player poses are a donor visual-prototype conversion only. Not Bulldog master art.
def retarget(im,role,move):
 # Derive the source's green hair point as a provisional head anchor.
 array=np.asarray(im)
 hair=(array[:,:,1]>80)&(array[:,:,1]>array[:,:,0]*1.25)&(array[:,:,1]>array[:,:,2]*1.25)&(array[:,:,3]>0)
 ys,xs=np.where(hair)
 head_anchor=(int(np.median(xs)),int(np.median(ys))) if len(xs)>5 else None
 # A colour class is identified from authentic per-pixel source palette, not an overall filter.
 # Costume texture is a preliminary sketch, NOT an anatomically approved Union Jack mapping.
 dark=np.zeros((im.height,im.width),dtype=bool)
 for rgb,(kind,_) in SOURCE_COLOURS.items():
  if kind in ('red','blue','dark'): dark |= (array[:,:,:3]==rgb).all(axis=2)&(array[:,:,3]>0)
 _,pant_x=np.where(dark)
 pant_mid=float(np.median(pant_x)) if len(pant_x) else im.width/2
 p=im.load(); w,h=im.size
 for y in range(h):
  for x in range(w):
   r,g,b,a=p[x,y]
   if not a: continue
   typ,new=SOURCE_COLOURS.get((r,g,b),(None,None))
   if move=='piledriver' and (r,g,b) in [(42,191,170),(0,126,126),(42,159,170)]:
    # Austin Idol donor green/teal costume becomes approximate Union Jack red/blue sections.
    new=(35,63,154) if x<pant_mid else (193,28,54)
    if (x-y//2)%10 in (0,1):new=(234,233,239)
    p[x,y]=(new[0],new[1],new[2],a)
    continue
   if move=='piledriver' and (r,g,b) in [(63,137,229),(32,94,169),(99,168,255),(125,164,216),(38,75,126)]:
    new=(237,237,242) if (x+y)%7 else (129,141,168)
    p[x,y]=(new[0],new[1],new[2],a)
    continue
   if move=='piledriver' and (r,g,b) in [(255,204,0),(151,151,91),(189,189,113),(212,95,0),(227,140,0),(253,253,195)]:
    new={(255,204,0):(120,65,34),(151,151,91):(78,42,28),(189,189,113):(108,61,39),(212,95,0):(90,48,32),(227,140,0):(151,90,51),(253,253,195):(199,138,75)}[(r,g,b)]
    p[x,y]=(new[0],new[1],new[2],a)
    continue
   if typ is None: continue
   if typ in ('red','blue','dark'):
    # Blue and red panels, with thin white diagonals, use the source garment mask.
    blue=x<pant_mid
    new=({True:(27,61,150),False:(181,22,50)}[blue] if typ!='dark' else ({True:(17,34,77),False:(103,14,41)}[blue]))
    if typ!='dark' and (x-y//2)%12 in (0,1):new=(230,231,239)
   if typ=='boot':
    new=(246,244,248) if (x+y)%8 else (150,160,186)
   p[x,y]=(new[0],new[1],new[2],a)
 if head_anchor is not None:
  # Source shape is not replaced: individual posed bodies remain source-derived.
  # For upright phases only, composite a scaled *copy* of our exact master head.
  gx,gy=head_anchor
  skin=(array[:,:,0]>120)&(array[:,:,0]>array[:,:,1]*1.13)&(array[:,:,1]>55)&(array[:,:,3]>0)
  sy,sx=np.where(skin)
  if len(sx)>20 and np.median(sy)>gy+3:
   head=Image.open('/mnt/data/Bulldog_stance_v4.png').convert('RGBA').crop((8,0,34,26))
   head=head.resize((21,21),Image.Resampling.NEAREST)
   im.alpha_composite(head,(gx-12,gy-5))
 return im
rows=[]; frames={}; references=[]
for key,(stem,specs) in MOVES.items():
 name=next(s for s in z.namelist() if '/Original/SpriteSheets/' in s and s.endswith('/'+stem+'.png'))
 approved=next(s for s in z.namelist() if '/Approved/AnimationSheets/' in s and s.endswith('/'+stem+'.png'))
 raw=z.read(name);open(R/'reference'/(stem+'_ORIGINAL.png'),'wb').write(raw)
 open(R/'reference'/(stem+'_APPROVED.png'),'wb').write(z.read(approved))
 im=Image.open(io.BytesIO(raw)).convert('RGBA')
 col=im.width//140; total=0;frames[key]={}
 for role,row,cols in specs:
  frames[key].setdefault(role,[])
  for c in cols:
   fr=im.crop((140*c,140*row,140*(c+1),140*(row+1)))
   if not fr.getbbox(): continue
   fr=retarget(fr,role,key)
   bbox=fr.getbbox(); sprite=fr.crop(bbox)
   # Preserve pixel edges while applying the same scale to the pose, using nearest-neighbour.
   fac=1.08 if key!='piledriver' else 1.0
   sprite=sprite.resize((round(sprite.width*fac),round(sprite.height*fac)),Image.Resampling.NEAREST)
   canvas=Image.new('RGBA',(192,192),(0,0,0,0))
   px=(192-sprite.width)//2;py=180-sprite.height
   if py<0: py=(192-sprite.height)//2
   canvas.alpha_composite(sprite,(px,py))
   idx=len(frames[key][role]);pout=R/'frames'/f'{key}_{role}_{idx:02d}.png';canvas.save(pout)
   frames[key][role].append(pout)
   rows.append({'move':key,'role':role,'frame':idx,'donor_id':stem,'original_row':row,'original_column':c,'file':pout.relative_to(R).as_posix(),'status':'DONOR_RETARGET_DRAFT_UNAPPROVED','reference_sha256':hashlib.sha256(raw).hexdigest()})
 refs={'move':key,'source_original':name,'source_approved':approved,'performer_frames':len(frames[key].get('performer',[])),'recipient_frames':len(frames[key].get('recipient',[]))}
 references.append(refs)
# Build visual sheet: real distinct source frame silhouettes, not repeated transformations of approved idle.
colour='#11141c';panel='#242a34';fg='#f2f5f8'
sheet=Image.new('RGB',(1680,2310),colour);d=ImageDraw.Draw(sheet)
font='/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'
F=lambda n:ImageFont.truetype(font,n)
d.text((45,27),'SUPER WRESTLEFEST   /   BRITISH BULLDOG',font=F(33),fill=fg)
d.text((45,80),'SPRITE SHEET V0.3 — REFERENCE-LED MOTION STUDY',font=F(25),fill='#d6c3e9')
d.text((45,117),'Approved master is unchanged. Action frames are donor-retarget drafts, NOT approved final character art.',font=F(17),fill='#e5b593')
master=Image.open(R/'approved_master_bulldog_v4.png').convert('RGBA').resize((52*3,94*3),Image.Resampling.NEAREST)
sheet.paste(master,(96,172),master)
d.text((300,195),'SUMMERSLAM 1992 MASTER  /  LOCKED',font=F(22),fill=fg)
d.text((300,239),'Original 52 x 94 RGBA sprite. Pixel-for-pixel preserved.',font=F(19),fill='#abb6ca')
d.text((300,274),'Motion is sourced from actual RetroMania sequence frames:',font=F(19),fill='#abb6ca')
d.text((300,305),'Running Powerslam · Gorilla Press · Vertical Suplex · Piledriver',font=F(19),fill='#abb6ca')
Y=[505,958,1411,1864]
for m,(move,title) in enumerate([('running_powerslam','01  RUNNING POWERSLAM'),('gorilla_press','02  GORILLA PRESS SLAM'),('delayed_vertical_suplex','03  DELAYED VERTICAL SUPLEX'),('piledriver','04  PILEDRIVER')]):
 y=Y[m];d.rectangle((32,y,1648,y+432),fill=panel)
 d.text((50,y+15),title,font=F(26),fill=fg)
 pp=frames[move]['performer'];rr=frames[move]['recipient'];d.text((50,y+53),f'Performer: {len(pp)} genuine donor poses, modified palette  |  Recipient: {len(rr)} separate source poses',font=F(16),fill='#c2cada')
 # display up to 8 frames each 188px with cell positioning, x 56 to 1560
 for j,role in enumerate(['performer','recipient']):
  seq=frames[move][role]; sel=[round(i*(len(seq)-1)/7) for i in range(8)] if len(seq)>7 else list(range(len(seq)))
  d.text((50,y+93+j*162),role.upper(),font=F(16),fill='#aabed2')
  for k,fi in enumerate(sel):
   im=Image.open(seq[fi]).convert('RGBA')
   im.thumbnail((170,124),Image.Resampling.NEAREST)
   x=55+k*198;cy=y+110+j*162
   sheet.paste(im,(x,cy),im)
   d.text((x+3,cy+124),f'F{fi:02}',font=F(13),fill='#c5c8d3')
sheet.save(R/'preview'/'SWF_Bulldog_V03_motion_reference_sheet.png')
# Animated sample using 2 independent frames aligned at same frame index; no claim pair synchronised yet.
from PIL import ImageDraw
for move in MOVES:
 pp=frames[move]['performer'];rr=frames[move]['recipient'];gif=[]
 for i in range(max(len(pp),len(rr))):
  stage=Image.new('RGBA',(480,240),(25,29,40,255));d2=ImageDraw.Draw(stage);d2.line((25,211,455,211),fill=(125,128,146,255),width=2)
  r=Image.open(rr[min(i,len(rr)-1)]).convert('RGBA');p=Image.open(pp[min(i,len(pp)-1)]).convert('RGBA');stage.alpha_composite(r,(42,16));stage.alpha_composite(p,(255,16))
  d2.text((12,7),f'{move}  F{i:02}',fill=(245,245,245))
  gif.append(stage.convert('RGB'))
 gif[0].save(R/'preview'/f'{move}_separate_lanes.gif',save_all=True,append_images=gif[1:],duration=105,loop=0,optimize=False)
with open(R/'frame_manifest.csv','w',newline='') as f:
 writer=csv.DictWriter(f,fieldnames=list(rows[0]));writer.writeheader();writer.writerows(rows)
json.dump({'stage':'V0.3 motion reference draft','master':'approved_master_bulldog_v4.png','master_sha256':hashlib.sha256((R/'approved_master_bulldog_v4.png').read_bytes()).hexdigest(),'sources':references,'caveat':'Recoloured donor poses, not yet fully original Bulldog anatomical, facial, Union Jack costume, paired contact, or game-certified frames.'},open(R/'reference_manifest.json','w'),indent=2)
(R/'README.md').write_text('''# British Bulldog V0.3 – reference-led motion study\n\n## Actual deliverable\n- Unmodified approved SummerSlam 1992 Bulldog master (52x94 RGBA).\n- Real distinct pose sequences drawn from original RetroMania animation sheets, separated into actor/recipient PNG frames and recoloured as preliminary Bulldog palette adaptation.\n- Four move families, all individual transparent 192x192 PNGs; source sheets retained separately and identified.\n- A sheet for visual inspection and GIFs for pose progression.\n\n## Not yet approved or claimed\nThe donor physiques, hair, gear silhouette, face and pose anatomy remain recognisably source-derived. Costume repainting is approximate, **not** Bulldog's finished Union Jack tights, white boots with lettering, nor the approved likeness transferred anatomically. Paired frames are **NOT** proven synchronised: GIF lanes are intentionally separate. Vertical Suplex has no validated delayed-hold extension. Piledriver is a Tombstone donor, not yet matched to the original WrestleFest piledriver. No gameplay integration. This is a reference-led motion study to replace rigid rotating-stance mockups, **not** release-ready animation.\n\n## Next production steps\nRe-illustrate true Bulldog identity per unique pose using master anatomy; authoritative move reference matching; manually inspect contact pivots and paired anchors; use live actor events, then visually inspect native gameplay. No protected masters or Royal Rumble changes.\n''')
# retain generating source
shutil.copyfile('/mnt/data/make_bulldog_v03.py',R/'scripts'/'make_bulldog_v03.py')
print('created',R,'frames',len(rows))
