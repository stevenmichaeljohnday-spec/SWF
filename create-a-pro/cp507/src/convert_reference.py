#!/usr/bin/env python3
"""Source-derived geometry proposal, preserving palette and frame order.
NOT an approved RetroMania WrestleFest look. Never alters original archives.
"""
import argparse, ctypes, hashlib, json, math
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
class Layout(ctypes.Structure):
 _fields_=[('source_w',ctypes.c_uint32),('source_h',ctypes.c_uint32),('canvas_w',ctypes.c_uint32),('canvas_h',ctypes.c_uint32),('scale_q16',ctypes.c_uint32),('source_pivot_x',ctypes.c_int32),('source_pivot_y',ctypes.c_int32),('canvas_pivot_x',ctypes.c_int32),('canvas_pivot_y',ctypes.c_int32)]
SIZE=140;CANVAS=192;COLS=8

def main():
 ap=argparse.ArgumentParser()
 ap.add_argument('--library',required=True);ap.add_argument('--sheets',required=True)
 ap.add_argument('--output',required=True);ap.add_argument('--mode',choices=['preview','all'],default='preview')
 args=ap.parse_args();srcroot=Path(args.sheets);dst=Path(args.output);dst.mkdir(parents=True,exist_ok=True)
 source=json.loads((srcroot/'source_sheets.json').read_text())['sheets']
 native=ctypes.CDLL(args.library);fn=native.swf507_transform_rgba
 fn.argtypes=[ctypes.c_void_p,ctypes.c_size_t,ctypes.c_void_p,ctypes.c_size_t,ctypes.POINTER(Layout)];fn.restype=ctypes.c_int
 actor_refs={};first={}
 for sheet in source:
  a=sheet['actor_group']
  if a in first:continue
  first[a]=sheet
  for entry in sheet['frame_layout']:
   if entry['lane']!=1:continue
   im=Image.open(srcroot/sheet['file']).convert('RGBA').crop((entry['x'],entry['y'],entry['x']+SIZE,entry['y']+SIZE))
   bbox=im.getchannel('A').getbbox()
   if bbox:
    actor_refs[a]={'source_reference_candidate':sheet['candidate'],'source_reference_stem':sheet['source_stem'],'source_ordinal':entry['ordinal'],'source_visible_bbox':bbox,'visible_height':bbox[3]-bbox[1]};break
  if a not in actor_refs:raise RuntimeError('no original reference frame '+a)
 def resize(im,actor,target):
  # constant per-actor geometry derived from reference pose; never normalize individual move frames
  h=actor_refs[actor]['visible_height'];q=round((target/h)*65536)
  if not 32768<=q<=131072:raise ValueError((actor,h,target,q))
  p=Layout(SIZE,SIZE,CANVAS,CANVAS,q,60,124,96,160)
  raw=im.tobytes();buf=ctypes.create_string_buffer(CANVAS*CANVAS*4)
  if not fn(raw,len(raw),buf,len(buf),ctypes.byref(p)):raise RuntimeError('native transform rejected')
  out=Image.frombytes('RGBA',(CANVAS,CANVAS),buf.raw)
  return out,q
 def original_on_canvas(im):
  canvas=Image.new('RGBA',(CANVAS,CANVAS));canvas.paste(im,(36,36));return canvas
 def background_image(im):
  grey=Image.new('RGB',im.size,(229,229,229));grey.paste(im,mask=im.getchannel('A'));return grey
 preview=[]
 for actor,sheet in first.items():
  f=next(z for z in sheet['frame_layout'] if z['lane']==1 and z['ordinal']==actor_refs[actor]['source_ordinal'])
  im=Image.open(srcroot/sheet['file']).convert('RGBA').crop((f['x'],f['y'],f['x']+SIZE,f['y']+SIZE))
  small,compact_q=resize(im,actor,90);large,arcade_q=resize(im,actor,104)
  actor_refs[actor].update({'compact_q16':compact_q,'arcade_q16':arcade_q,'compact_target_visible_height':90,'arcade_target_visible_height':104,'source_pivot':[60,124],'output_pivot':[96,160],'canvas':[CANVAS,CANVAS]})
  preview.append((actor,im,small,large))
 # Five-by-five actor group previews. Original source, compact candidate and arcade candidate per actor.
 for n in range(0,len(preview),5):
  block=preview[n:n+5];image=Image.new('RGB',(5*3*196,226),(250,250,250));draw=ImageDraw.Draw(image)
  for k,(actor,orig,small,large) in enumerate(block):
   for j,view in enumerate((original_on_canvas(orig),small,large)):
    pos=(k*3+j)*196
    image.paste(background_image(view),(pos,24))
    draw.text((pos+4,5),actor[:20] if j==0 else ('COMPACT 90PX' if j==1 else 'ARCADE 104PX'),fill=(20,20,20))
  image.save(dst/f'review_{n//5+1:02d}.png',compress_level=5)
 manifest={'status':'PROPOSED_GEOMETRY_ONLY_NOT_VISUALLY_APPROVED','original_art':'untouched','palettes':'source preserved','timing':'original source ordinals, NOT authentic runtime timing','roles':'not authenticated','source_sheet_count':len(source),'actor_reference_calibrations':actor_refs,'generated_animation_sheets':0,'converted_frames':0}
 if args.mode=='all':
  target=dst/'source_order_geometry_104px';target.mkdir(exist_ok=True)
  output_records=[];count=0
  for i,sheet in enumerate(source):
   group=sheet['actor_group'];name=sheet['file'];source_im=Image.open(srcroot/name).convert('RGBA')
   rows=source_im.height//SIZE
   out=Image.new('RGBA',(COLS*CANVAS,rows*CANVAS))
   records=[]
   for f in sheet['frame_layout']:
    crop=source_im.crop((f['x'],f['y'],f['x']+SIZE,f['y']+SIZE))
    converted,q=resize(crop,group,104)
    xx=(f['x']//SIZE)*CANVAS; yy=(f['y']//SIZE)*CANVAS
    out.paste(converted,(xx,yy))
    # NN preserves only actual original nontransparent RGBAs; never invents colours.
    records.append({'lane':f['lane'],'ordinal':f['ordinal'],'x':xx,'y':yy,'source_rgba_sha256':f['sha256']})
    count+=1
   out.save(target/name,compress_level=3)
   output_records.append({'file':name,'actor_group':group,'source_candidate':sheet['candidate'],'source_stem':sheet['source_stem'],'scale_q16':actor_refs[group]['arcade_q16'],'frames':records})
   if i%100==0:print('converted_sheets',i+1,flush=True)
  manifest.update({'generated_animation_sheets':len(output_records),'converted_frames':count})
  (target/'geometry_source_ordinal_manifest.json').write_text(json.dumps(output_records,separators=(',',':'))+'\n')
 (dst/'proposed_geometry_manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
 print('SWF507_CONVERSION_ARTIFACT_PASS',len(actor_refs),'actors',manifest['generated_animation_sheets'],'sheets',manifest['converted_frames'],'frames')
if __name__=='__main__':main()
