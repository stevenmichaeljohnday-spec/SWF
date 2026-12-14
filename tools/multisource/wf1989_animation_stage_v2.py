#!/usr/bin/env python3
"""CP452: source-verified, non-destructive Superstars 1989 animation intake.

- Supports PARTIAL preview clips, unlike CP451's full-set-only staging.
- A single explicit 1989 actor-space scale applies to every variable-size pose.
- Source frame hashes, precise original ticks and offsets must be manifest-supplied.
- Uses CP451 Clang-built native Treatment D palette converter; reference exact
  mode works only for an authenticated, hash-locked approved reference pose.
- All incomplete/unapproved clips are STAGING ONLY, never native gameplay.
"""
from __future__ import annotations
import argparse
import ctypes
import hashlib
import json
import re
import shutil
import tempfile
from pathlib import Path
from PIL import Image

ACTORS={
    'Hulk Hogan': {'id':19890021, 'natural':(44,87), 'target':(54,106), 'recipe':'Hogan'},
    'Andre the Giant': {'id':19890020, 'natural':(49,102), 'target':(56,118), 'recipe':'Andre'},
}
class Audit(ctypes.Structure):
    _fields_=[('palette_pixels',ctypes.c_uint32),
              ('source_pose_exceptions',ctypes.c_uint32),
              ('refined_pixels',ctypes.c_uint32),
              ('approval_is_pose_only',ctypes.c_uint8)]

def sha256(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def require(b,message):
    if not b:raise ValueError(message)

def convert(lib,recipe,im,reference_exact):
    raw=im.tobytes(); n=len(raw)
    inp=(ctypes.c_uint8*n).from_buffer_copy(raw)
    out=(ctypes.c_uint8*n)()
    audit=Audit()
    result=lib.wf1989_convert(recipe,inp,im.width,im.height,
                              2 if reference_exact else 1,out,n,ctypes.byref(audit))
    require(result==0,f'Clang Treatment D converter rejected frame (result {result})')
    return Image.frombytes('RGBA',im.size,bytes(out)),audit

def stage(manifest_file:Path,library_file:Path,output_path:Path):
    manifest_file=manifest_file.resolve();library_file=library_file.resolve();output_path=output_path.resolve()
    source_dir=manifest_file.parent
    m=json.loads(manifest_file.read_text())
    require(m.get('schema')==2 and m.get('source')=='superstars1989','schema/source mismatch')
    actor=ACTORS.get(m.get('actor'));require(actor is not None,'actor palette recipe not approved')
    require(m.get('config_id')==actor['id'] and m.get('source_authenticated') is True,
            'actor/config/source authentication missing')
    natural=m.get('natural_base');native=m.get('target_base');
    require(natural==list(actor['natural']) and native==list(actor['target']),
            'wrong immutable geometry basis')
    clips=m.get('clips');require(isinstance(clips,list) and clips,'no clips provided')
    require(not output_path.exists(),'destination already exists; source cannot be overwritten')
    require(output_path!=source_dir and source_dir not in output_path.parents,
            'cannot stage inside the private source directory')
    require(output_path.parent.is_dir(),'output parent does not exist')
    dll=ctypes.CDLL(str(library_file))
    dll.wf1989_treatment_d_recipe.argtypes=[ctypes.c_char_p]
    dll.wf1989_treatment_d_recipe.restype=ctypes.c_void_p
    dll.wf1989_convert.argtypes=[ctypes.c_void_p,ctypes.POINTER(ctypes.c_uint8),
        ctypes.c_uint32,ctypes.c_uint32,ctypes.c_int,ctypes.POINTER(ctypes.c_uint8),
        ctypes.c_size_t,ctypes.POINTER(Audit)]
    dll.wf1989_convert.restype=ctypes.c_int
    recipe=dll.wf1989_treatment_d_recipe(actor['recipe'].encode());require(recipe,'native recipe absent')
    tmp=Path(tempfile.mkdtemp(prefix='cp452_staging_',dir=output_path.parent))
    try:
        results=[];seen=set()
        for clip in clips:
            name=clip.get('clip_id');frames=clip.get('frames');count=clip.get('frame_count')
            require(isinstance(name,str) and re.fullmatch(r'[A-Za-z0-9_]{1,48}',name) and name not in seen,
                    'unsafe or duplicate clip id')
            seen.add(name)
            require(isinstance(count,int) and 1<=count<=512 and isinstance(frames,list) and len(frames)==count,
                    'incomplete source clip')
            require([f.get('ordinal') for f in frames]==list(range(count)),
                    'missing, duplicate or unordered source frame')
            sequence_verified=clip.get('complete_source_sequence') is True
            timing_verified=clip.get('original_timing_verified') is True
            is_preview=not (sequence_verified and timing_verified)
            entries=[];tick=0
            for f in frames:
                filename=f.get('file');digest=f.get('sha256');pos=f.get('anchor_source')
                duration=f.get('duration_ticks');origin=f.get('offset_source')
                require(isinstance(filename,str) and re.fullmatch(r'[A-Za-z0-9_.-]{1,120}',filename)
                        and filename not in ('.','..'),'unsafe source frame filename')
                file=(source_dir/filename).resolve()
                require(file.parent==source_dir and file.is_file() and not file.is_symlink(),
                        'source file missing or escaped root')
                require(isinstance(digest,str) and re.fullmatch(r'[a-f0-9]{64}',digest) and sha256(file)==digest,
                        'source fingerprint mismatch')
                require(isinstance(pos,list) and len(pos)==2 and all(type(n) is int and -32768<=n<=32768 for n in pos),
                        'missing source anatomical anchor')
                require(isinstance(origin,list) and len(origin)==2 and all(type(n) is int and -32768<=n<=32768 for n in origin),
                        'missing original actor-space offset')
                require(type(duration) is int and 1<=duration<=36000,
                        'missing explicit original frame duration')
                require(tick+duration<0xffffffff,'clip exceeds deterministic timeline')
                with Image.open(file) as image:
                    require(image.mode=='RGBA','source PNG must be RGBA, no implicit colour/alpha conversion')
                    raw=image.copy()
                w,h=raw.size
                require(0<w<=4096 and 0<h<=4096,'source image out of bounds')
                tw=(w*actor['target'][0]+actor['natural'][0]//2)//actor['natural'][0]
                th=(h*actor['target'][1]+actor['natural'][1]//2)//actor['natural'][1]
                require(0<tw<=8192 and 0<th<=8192,'output frame dimensions invalid')
                # Per-frame SOURCE pixel geometry changes, but canonical actor space scale never changes.
                is_ref=f.get('approved_reference_pose') is True
                input_space=f.get('input_space','natural_source')
                require(input_space in ('natural_source','approved_native_canvas'),
                        'unknown source coordinate system')
                if input_space=='approved_native_canvas':
                    require(is_ref and m.get('reference_sheet_verified') is True,
                            'approved canvas requires reviewed hash-locked exact pose')
                    require(raw.size==actor['target'], 'approved canvas dimensions mismatch')
                    scaled=raw;tw,th=raw.size
                else:
                    scaled=raw.resize((tw,th),Image.Resampling.NEAREST)
                    require(not is_ref, 'exact reference is in approved native canvas, not natural source')
                converted,audit=convert(dll,recipe,scaled,is_ref)
                dest=tmp/name/f'{f["ordinal"]:04d}.png'
                dest.parent.mkdir(parents=True,exist_ok=True)
                converted.save(dest)
                # Rounding ties away from zero matches CP448 geometry behavior.
                def anchor_coord(n,target,source):
                    v=abs(n)*target
                    return (v+source//2)//source * (1 if n>=0 else -1)
                if input_space=='approved_native_canvas':
                    anchor_native=pos[:];offset_native=origin[:]
                else:
                    anchor_native=[anchor_coord(pos[i],actor['target'][i],actor['natural'][i]) for i in range(2)]
                    offset_native=[anchor_coord(origin[i],actor['target'][i],actor['natural'][i]) for i in range(2)]
                entries.append({'ordinal':f['ordinal'],'source_sha256':digest,'output_sha256':sha256(dest),
                                'source_dimensions':[w,h],'native_dimensions':[tw,th],
                                'anchor_source':pos,'anchor_native':anchor_native,
                                'offset_source':origin,'offset_native':offset_native,
                                'start_tick':tick,'duration_ticks':duration,
                                'duration_provenance':'original_verified' if timing_verified else 'preview_declared_unverified',
                                'input_space':input_space,
                                'approved_standing_reference_only':is_ref,
                                'visual_approved':is_ref,
                                'treatment_mode':'D_exact_reference' if is_ref else 'D_palette_only_unapproved_pose',
                                'native_combat_mapped':False})
                tick+=duration
            results.append({'clip_id':name,'frame_count':count,'total_ticks':tick,'frames':entries,
                            'source_sequence_complete':sequence_verified,
                            'source_timing_verified':timing_verified,
                            'preview_only':True,'releasable':False})
        summary={'schema':2,'actor':m['actor'],'config_id':actor['id'],
                 'source':'superstars1989','geometry':'immutable_actor_basis',
                 'roster_independently_registered':True,
                 'visual_sequence_certified':False,'native_gameplay_certified':False,
                 'clips':results}
        (tmp/'STAGING_AUDIT.json').write_text(json.dumps(summary,indent=2,sort_keys=True)+'\n')
        tmp.rename(output_path)
        return summary
    except BaseException:
        shutil.rmtree(tmp,ignore_errors=True)
        raise

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--manifest',type=Path,required=True)
    p.add_argument('--library',type=Path,required=True)
    p.add_argument('--out',type=Path,required=True)
    a=p.parse_args()
    print(json.dumps(stage(a.manifest,a.library,a.out),indent=2))
