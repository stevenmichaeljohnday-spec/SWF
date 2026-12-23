#!/usr/bin/env python3
"""Audit original YYTEX source pixels for CP502 *name-based* animation candidates.
Donor-only: no animation times, role certification, or gameplay data are inferred.
"""
import argparse,csv,collections,hashlib,json,subprocess,tempfile
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont

p=argparse.ArgumentParser()
p.add_argument('--frames',required=True,type=Path)
p.add_argument('--candidates',required=True,type=Path)
p.add_argument('--atlases',required=True,type=Path)
p.add_argument('--donor',required=True,type=Path)
p.add_argument('--decoder',required=True,type=Path)
p.add_argument('--out',required=True,type=Path)
a=p.parse_args(); a.out.mkdir(parents=True,exist_ok=True)
assert a.decoder.is_file()
C=list(csv.DictReader(a.candidates.open(newline='')))
F=list(csv.DictReader(a.frames.open(newline='')))
T={int(x['texture_id']):x for x in csv.DictReader(a.atlases.open(newline=''))}
assert len(C)==846 and len(F)==11541
bytex=collections.defaultdict(list)
for x in F:
 tid=int(x['texture_id']); t=T[tid]; assert t['original_file'],(tid,t)
 bytex[tid].append(x)
seen=set(); result={}; perframe=[]; empty_digest=hashlib.sha256(bytes(140*140*4)).hexdigest()
with tempfile.TemporaryDirectory(prefix='swf_cp503_') as scratch:
 tmp=Path(scratch)
 for tid in sorted(bytex):
  bank=T[tid]; file=a.donor/bank['original_file'];assert file.is_file(),file
  assert hashlib.sha256(file.read_bytes()).hexdigest()==bank['sha256'],file
  rgba=tmp/'source.rgba'
  sub=subprocess.run([str(a.decoder),str(file),str(rgba)],capture_output=True,text=True)
  if sub.returncode:raise RuntimeError((file,sub.stderr))
  w,h=int(bank['width']),int(bank['height']); data=rgba.read_bytes(); assert len(data)==w*h*4
  atlas=Image.frombytes('RGBA',(w,h),data)
  for frame in bytex[tid]:
   key=(int(frame['candidate_index']),frame['role_name_hint'],int(frame['ordinal']))
   assert key not in seen,key;seen.add(key)
   x,y,sw,sh,ox,oy,cw,ch=(int(frame[k]) for k in ['source_x','source_y','source_w','source_h','offset_x','offset_y','canvas_w','canvas_h'])
   assert cw==ch==140 and sw>0 and sh>0 and x>=0 and y>=0 and x+sw<=w and y+sh<=h
   assert ox>=0 and oy>=0 and ox+sw<=cw and oy+sh<=ch,(key,ox,oy,sw,sh)
   tile=atlas.crop((x,y,x+sw,y+sh)); canvas=Image.new('RGBA',(cw,ch));canvas.paste(tile,(ox,oy))
   pix=canvas.tobytes(); digest=hashlib.sha256(pix).hexdigest(); alpha=canvas.getchannel('A');bbox=alpha.getbbox();hist=alpha.histogram()
   nonzero=140*140-hist[0];opaque=hist[255]
   rec={**frame,'rgba_canvas_sha256':digest,'nontransparent_pixels':nonzero,'opaque_pixels':opaque,'visible_bbox_x0':bbox[0] if bbox else -1,'visible_bbox_y0':bbox[1] if bbox else -1,'visible_bbox_x1':bbox[2] if bbox else -1,'visible_bbox_y1':bbox[3] if bbox else -1,'source_pixel_blank':int(not bool(bbox)),'pixel_holds_previous_frame':0,'confirmed_real_source_pixels':1}
   result[key]=rec
   canvas.close();tile.close();alpha.close()
  atlas.close();rgba.unlink()
assert len(seen)==len(F)
by_pair=collections.defaultdict(lambda:collections.defaultdict(list))
for (idx,role,ordn),rec in result.items():by_pair[idx][role].append(rec)
summary=[];gallery=[];name_hints={}
for c in C:
 i=int(c['candidate_index']);rs=by_pair[i];assert set(rs)=={'in','counterpart'}
 records={}
 for role,idcol,countcol in [('in','recipient_sprite_id','recipient_frames'),('counterpart','performer_sprite_id','performer_frames')]:
  frames=sorted(rs[role],key=lambda r:int(r['ordinal']))
  assert len(frames)==int(c[countcol]) and [int(f['ordinal']) for f in frames]==list(range(len(frames)))
  assert len({int(f['sprite_id']) for f in frames})==1 and int(frames[0]['sprite_id'])==int(c[idcol])
  for j in range(1,len(frames)):
   frames[j]['pixel_holds_previous_frame']=int(frames[j]['rgba_canvas_sha256']==frames[j-1]['rgba_canvas_sha256'])
  records[role]=frames
 incoming=records['in'];outgoing=records['counterpart'];both=incoming+outgoing
 summary.append({'candidate_index':i,'actor_group':c['actor_group'],'move_stem':c['move_stem'],'in_sprite_id':c['recipient_sprite_id'],'out_sprite_id':c['performer_sprite_id'],'in_frames':len(incoming),'out_frames':len(outgoing),'in_visible_frames':sum(not f['source_pixel_blank'] for f in incoming),'out_visible_frames':sum(not f['source_pixel_blank'] for f in outgoing),'in_repeated_adjacent_frames':sum(f['pixel_holds_previous_frame'] for f in incoming),'out_repeated_adjacent_frames':sum(f['pixel_holds_previous_frame'] for f in outgoing),'source_placeholder_1x1':sum(f['potential_placeholder_1x1']=='true' for f in both),'pixel_blank_frames':sum(f['source_pixel_blank'] for f in both),'unique_pixel_frame_hashes':len({f['rgba_canvas_sha256'] for f in both}),'source_frames_verified':len(both),'role_authentication':0,'timing_authentication':0})
for idx in range(len(C)):
 for role in ('in','counterpart'):
  perframe+=sorted(by_pair[idx][role],key=lambda r:int(r['ordinal']))
assert len(perframe)==11541
with (a.out/'source_pixel_frame_evidence.csv').open('w',newline='') as f:
 w=csv.DictWriter(f,fieldnames=list(perframe[0]));w.writeheader();w.writerows(perframe)
with (a.out/'source_pixel_candidate_summary.csv').open('w',newline='') as f:
 w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
with (a.out/'pixel_validation_native.tsv').open('w') as f:
 for r in summary:f.write('\t'.join(str(r[k]) for k in ['candidate_index','in_sprite_id','out_sprite_id','in_frames','out_frames','in_visible_frames','out_visible_frames','in_repeated_adjacent_frames','out_repeated_adjacent_frames','source_placeholder_1x1','pixel_blank_frames','unique_pixel_frame_hashes','source_frames_verified','role_authentication','timing_authentication'])+'\n')
report={'source_frame_records':len(F),'candidate_count':len(C),'original_atlas_pages':len(bytex),'actors':len({c['actor_group'] for c in C}),'verified_source_rgba_pixels':len(F)*140*140,'blank_source_frame_records':sum(f['source_pixel_blank'] for f in perframe),'adjacent_duplicate_frame_records':sum(f['pixel_holds_previous_frame'] for f in perframe),'source_placeholder_1x1':sum(f['potential_placeholder_1x1']=='true' for f in perframe),'unique_cropped_canvas_sha256':len({f['rgba_canvas_sha256'] for f in perframe}),'roles_authenticated':0,'timing_authenticated':0,'input_crosswalk_sha256':hashlib.sha256(a.frames.read_bytes()).hexdigest(),'input_candidates_sha256':hashlib.sha256(a.candidates.read_bytes()).hexdigest(),'source_pixel_evidence_sha256':hashlib.sha256((a.out/'source_pixel_frame_evidence.csv').read_bytes()).hexdigest(),'candidate_pixel_summary_sha256':hashlib.sha256((a.out/'source_pixel_candidate_summary.csv').read_bytes()).hexdigest(),'native_tsv_sha256':hashlib.sha256((a.out/'pixel_validation_native.tsv').read_bytes()).hexdigest()}
(a.out/'audit_report.json').write_text(json.dumps(report,indent=2,sort_keys=True)+'\n')
print(json.dumps(report,sort_keys=True))
