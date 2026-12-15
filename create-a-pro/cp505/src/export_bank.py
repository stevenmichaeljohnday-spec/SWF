#!/usr/bin/env python3
"""Package real source-canvas animation frames into a seekable, deduplicated SWF donor bank.
Name-correlated source sequences only: no claim of paired-role semantics or timing.
"""
import argparse,csv,collections,hashlib,struct,subprocess,tempfile,zlib,json
from pathlib import Path
from PIL import Image
MAGIC=b'SWF505B1'; WIDTH=HEIGHT=140; RAW=140*140*4
H='<8s7I'; CLIP='<5I'; ENTRY='<QIII32s'; HEADER=struct.calcsize(H); CES=struct.calcsize(CLIP); EES=struct.calcsize(ENTRY)

def execute():
 p=argparse.ArgumentParser()
 p.add_argument('--evidence',type=Path,required=True);p.add_argument('--candidates',type=Path,required=True)
 p.add_argument('--atlas-index',type=Path,required=True);p.add_argument('--donor',type=Path,required=True);p.add_argument('--decoder',type=Path,required=True)
 p.add_argument('--out',type=Path,required=True);a=p.parse_args();a.out.mkdir(parents=True,exist_ok=True)
 rows=list(csv.DictReader(a.evidence.open(newline=''))); candidates=list(csv.DictReader(a.candidates.open(newline='')))
 assert len(rows)==11541 and len(candidates)==846
 atlas={int(t['texture_id']):t for t in csv.DictReader(a.atlas_index.open(newline=''))}
 groups=collections.defaultdict(list)
 for r in rows:groups[int(r['texture_id'])].append(r)
 indexed={};compressed=[];seen={};verified=0;size_raw=0;blank=0
 # Iterate by atlas, keeping only one decoded atlas in memory at once.
 with tempfile.TemporaryDirectory(prefix='swf505_') as td:
  temp=Path(td)
  for texid,subset in sorted(groups.items()):
   spec=atlas[texid];fn=a.donor/spec['original_file'];assert fn.exists(),fn
   assert hashlib.sha256(fn.read_bytes()).hexdigest()==spec['sha256'],fn
   dest=temp/'decoded.rgba';proc=subprocess.run([str(a.decoder),str(fn),str(dest)],capture_output=True,text=True)
   if proc.returncode:raise RuntimeError(str(fn)+': '+proc.stderr)
   w,h=int(spec['width']),int(spec['height']);data=dest.read_bytes();dest.unlink();assert len(data)==w*h*4
   image=Image.frombytes('RGBA',(w,h),data);del data
   for r in subset:
    key=(int(r['candidate_index']),0 if r['role_name_hint']=='in' else 1,int(r['ordinal']))
    assert key not in indexed,key
    x,y,sw,sh,ox,oy=(int(r[k]) for k in ('source_x','source_y','source_w','source_h','offset_x','offset_y'))
    assert 0<=x<=w-sw and 0<=y<=h-sh and 0<=ox<=WIDTH-sw and 0<=oy<=HEIGHT-sh
    tile=image.crop((x,y,x+sw,y+sh));canvas=Image.new('RGBA',(WIDTH,HEIGHT));canvas.paste(tile,(ox,oy));raw=canvas.tobytes();tile.close();canvas.close()
    digest=hashlib.sha256(raw).hexdigest();assert digest==r['rgba_canvas_sha256'],key
    if digest not in seen:
     seen[digest]=len(compressed);compressed.append((zlib.compress(raw,1),zlib.crc32(raw),bytes.fromhex(digest)))
    indexed[key]=(seen[digest],int(r['sprite_id']));verified+=1;size_raw+=len(raw);blank+=int(r['source_pixel_blank'])
   image.close()
 cliprows=[];refs=[];manifest=[]
 for c in candidates:
  idx=int(c['candidate_index'])
  for role,srcid,count,nm in ((0,'recipient_sprite_id','recipient_frames','recipient_name_candidate'),(1,'performer_sprite_id','performer_frames','performer_name_candidate')):
   first=len(refs);length=int(c[count]);sprite=int(c[srcid]);assert length>0
   for order in range(length):
    id_,source_sprite=indexed[(idx,role,order)];assert source_sprite==sprite
    refs.append(id_)
   cliprows.append((idx,role,sprite,first,length))
   manifest.append({'candidate_index':idx,'actor_group':c['actor_group'],'source_name':c[nm],'move_name_hint':c['move_stem'],'source_sprite_id':sprite,'role_name_hint':'in' if role==0 else 'counterpart','frame_count':length,'first_frame_ref':first,'duration':None,'role_authenticated':False,'timing_authenticated':False,'cross_wrestler_pair_authenticated':False})
 assert len(cliprows)==1692 and len(refs)==11541 and verified==len(refs)
 start=HEADER+len(cliprows)*CES+len(refs)*4+len(compressed)*EES
 with (a.out/'swf505_recovered_animation_bank.swf505').open('wb') as f:
  f.write(struct.pack(H,MAGIC,1,WIDTH,HEIGHT,len(cliprows),len(refs),len(compressed),0))
  for c in cliprows:f.write(struct.pack(CLIP,*c))
  for ref in refs:f.write(struct.pack('<I',ref))
  pos=start
  for comp,crc,digest in compressed:
   f.write(struct.pack(ENTRY,pos,len(comp),crc,RAW,digest));pos+=len(comp)
  assert f.tell()==start
  for comp,crc,digest in compressed:f.write(comp)
  assert f.tell()==pos
 json_path=a.out/'swf505_source_clip_manifest.json'
 json_path.write_text(json.dumps({'schema':'SWF505 donor clip manifest v1','canvas':'RGBA8888 140x140','sequence_authentication':'SOURCE_NAME_HINT_ONLY','artistic_conversion':'UNAPPROVED_SOURCE_PIXELS','clips':manifest},indent=2)+'\n')
 summary={'candidate_relationships':len(candidates),'source_name_clips':len(cliprows),'source_frame_references':len(refs),'unique_real_rgba_frames':len(compressed),'blank_original_frame_references':blank,'source_atlas_pages_used':len(groups),'original_raw_canvas_bytes':size_raw,'archive_bytes':pos,'bank_sha256':hashlib.sha256((a.out/'swf505_recovered_animation_bank.swf505').read_bytes()).hexdigest(),'source_evidence_sha256':hashlib.sha256(a.evidence.read_bytes()).hexdigest(),'assumptions':'Source artwork only; no performer/recipient, synchronisation, animation-speed or conversion approval asserted.'}
 (a.out/'export_report.json').write_text(json.dumps(summary,indent=2)+'\n');print('SWF505_DONOR_BANK_EXPORT_PASS',json.dumps(summary))
if __name__=='__main__':execute()
