#!/usr/bin/env python3
"""CP451: fail-closed WWF Superstars native C Treatment-D animation intake.
Input original PNGs and manifest stay private. No guessed frames or combat mappings.
All frames share one character-space geometry transform (never auto-fit per pose).
"""
from __future__ import annotations
import argparse, ctypes, hashlib, json, os, shutil, tempfile
from pathlib import Path
from PIL import Image

KNOWN={
 'Hulk Hogan':(19890021,54,106,'Hogan'),
 'Andre the Giant':(19890020,56,118,'Andre'),
}
class Audit(ctypes.Structure):
 _fields_=[('palette_pixels',ctypes.c_uint32),('source_pose_exceptions',ctypes.c_uint32),('refined_pixels',ctypes.c_uint32),('approval_is_pose_only',ctypes.c_uint8)]

def digest(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()

def run(manifest_path:Path,library_path:Path,destination:Path):
 manifest_path=manifest_path.resolve();destination=destination.resolve()
 root=manifest_path.parent
 m=json.loads(manifest_path.read_text())
 if m.get('schema')!=1 or m.get('source')!='superstars1989' or m.get('actor') not in KNOWN:
  raise ValueError('unapproved Superstars actor/source schema')
 config,w,h,recipe=KNOWN[m['actor']]
 if m.get('config_id')!=config or m.get('approved_canvas')!=[w,h] or not m.get('source_authenticated'):
  raise ValueError('independent era configuration, source or approved geometry mismatch')
 if not m.get('source_sequences_complete'):
  raise ValueError('incomplete source animation library: refuse import')
 if not isinstance(m.get('clips'),list) or not m['clips']:
  raise ValueError('no source animations')
 if destination.exists():raise ValueError('destination already exists; source files will not be overwritten')
 if destination==root or root in destination.parents:raise ValueError('destination must be outside private source folder')
 dll=ctypes.CDLL(str(library_path.resolve()))
 dll.wf1989_treatment_d_recipe.argtypes=[ctypes.c_char_p]
 dll.wf1989_treatment_d_recipe.restype=ctypes.c_void_p
 dll.wf1989_convert.argtypes=[ctypes.c_void_p,ctypes.POINTER(ctypes.c_uint8),ctypes.c_uint32,ctypes.c_uint32,ctypes.c_int,ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t,ctypes.POINTER(Audit)]
 dll.wf1989_convert.restype=ctypes.c_int
 r=dll.wf1989_treatment_d_recipe(recipe.encode())
 if not r:raise ValueError('missing native Treatment D recipe')
 tmp=Path(tempfile.mkdtemp(prefix='wf1989_stage_',dir=destination.parent))
 results=[]
 try:
  for clip in m['clips']:
   frames=clip.get('frames',[]);n=clip.get('frame_count')
   name=clip.get('clip_id')
   if not isinstance(name,str) or not name or not name.replace('_','').isalnum() or not isinstance(n,int) or n<1 or n>512 or len(frames)!=n:
    raise ValueError('invalid source clip or incomplete frame count')
   if [f.get('ordinal') for f in frames]!=list(range(n)):
    raise ValueError('missing, duplicate or out-of-order original source frames')
   for frame in frames:
    file=frame.get('file');hash_expected=frame.get('sha256')
    anchor=frame.get('anchor')
    if not isinstance(file,str) or '/' in file or '\\' in file or file in ('','.','..') or not isinstance(hash_expected,str) or len(hash_expected)!=64:
     raise ValueError('unsafe/unverified source frame')
    path=(root/file).resolve()
    if not path.is_file() or path.parent!=root or digest(path)!=hash_expected:
     raise ValueError('source hash mismatch')
    if not isinstance(anchor,list) or len(anchor)!=2 or not all(isinstance(v,int) and 0<=v<=8192 for v in anchor):
     raise ValueError('missing native source sprite anchor')
    im=Image.open(path).convert('RGBA')
    if im.size!=(w,h):raise ValueError('source frames must be on the same fixed approved character canvas (no per-frame cropping)')
    raw=im.tobytes();size=len(raw)
    arr=(ctypes.c_uint8*size).from_buffer_copy(raw)
    output=(ctypes.c_uint8*size)()
    audit=Audit()
    rc=dll.wf1989_convert(r,arr,w,h,1,output,size,ctypes.byref(audit))
    if rc:raise ValueError(f'palette conversion rejected original frame: rc={rc}')
    dest=tmp/name/f'{frame["ordinal"]:04d}.png';dest.parent.mkdir(parents=True,exist_ok=True)
    Image.frombytes('RGBA',(w,h),bytes(output)).save(dest)
    results.append({'clip_id':name,'ordinal':frame['ordinal'],'source_sha256':hash_expected,
      'render_sha256':digest(dest),'anchor':anchor,'width':w,'height':h,'treatment':'D_palette_only_unapproved_pose',
      'source_frame_pixels_preserved':True})
  summary={'source':'superstars1989','actor':m['actor'],'config_id':config,'treatment':'D_palette_only_unapproved_pose',
   'sequence_frame_count':len(results),'complete_source_claim_from_manifest':True,
   'source_poses_manually_approved':False,'native_gameplay_certified':False,'frames':results}
  (tmp/'STAGING_AUDIT.json').write_text(json.dumps(summary,indent=2))
  tmp.rename(destination)
  return summary
 except BaseException:
  shutil.rmtree(tmp,ignore_errors=True)
  raise

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--manifest',type=Path,required=True);p.add_argument('--library',type=Path,required=True);p.add_argument('--out',type=Path,required=True)
 a=p.parse_args();print(json.dumps(run(a.manifest,a.library,a.out),indent=2))
