#!/usr/bin/env python3
"""CP454 immutable trace intake for WWF Superstars M68000 sprite RAM.

This does not infer animation timing or assign wrestlers to tile groups.
A supplied per-frame capture is evidence only when provenance is independently
reviewed. No supplied manifest can itself certify native gameplay.
"""
import argparse, ctypes, hashlib, json, re, tempfile, shutil
from pathlib import Path

N=204
class Part(ctypes.Structure):
    _fields_=[('tile',ctypes.c_uint16),('x',ctypes.c_int32),('y',ctypes.c_int32),
              ('palette_bank',ctypes.c_uint8),('flipx',ctypes.c_uint8),
              ('flipy',ctypes.c_uint8),('record_index',ctypes.c_uint16)]
class Frame(ctypes.Structure):
    _fields_=[('parts',Part*N),('count',ctypes.c_uint32),
              ('enabled_records',ctypes.c_uint32),('disabled_records',ctypes.c_uint32),
              ('source_ram_verified',ctypes.c_uint8)]

def process(manifest_path,lib_path,out_dir):
    mp=Path(manifest_path).resolve();root=mp.parent
    output=Path(out_dir).resolve();lib=ctypes.CDLL(str(Path(lib_path).resolve()))
    lib.wf1989_assemble_sprite_ram.argtypes=[ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t,ctypes.c_int,ctypes.POINTER(Frame)]
    lib.wf1989_assemble_sprite_ram.restype=ctypes.c_int
    obj=json.loads(mp.read_text())
    if output.exists() or output==root or root in output.parents:
        raise ValueError('no overwrite or write into source tree')
    if obj.get('schema')!=1 or obj.get('game')!='wwfsstaru7' or obj.get('ram_start')!='0x100000':
        raise ValueError('wrong platform/schema/RAM region')
    if obj.get('byte_order')!='big' or not isinstance(obj.get('frames'),list) or not obj['frames']:
        raise ValueError('sprite RAM must have sequential original frames')
    if obj.get('capture_variant') not in ('basicfun_wwe17','mame_original','unverified_fixture'):
        raise ValueError('unrecognised source capture provenance')
    seen=set();result=[];last_index=-1;last_us=-1;last_hash=None
    for item in obj['frames']:
        if not isinstance(item,dict):raise ValueError('bad frame')
        index=item.get('index');ts=item.get('timestamp_us');name=item.get('ram_file');digest=item.get('sha256');flipped=item.get('screen_flipped')
        if type(index)!=int or index!=last_index+1 or type(ts)!=int or ts<=last_us or type(flipped)!=bool:
            raise ValueError('frame loss/reorder or unverified time ordering')
        if type(name)!=str or not re.fullmatch(r'[A-Za-z0-9_.-]+\.bin',name) or name in seen or name in ('.bin','..bin'):
            raise ValueError('missing, repeated or unsafe path')
        if type(digest)!=str or not re.fullmatch('[0-9a-f]{64}',digest):
            raise ValueError('missing raw snapshot SHA256')
        seen.add(name);p=(root/name).resolve()
        if not p.is_file() or p.parent!=root:raise ValueError('missing source RAM file')
        raw=p.read_bytes()
        if len(raw)!=1024 or hashlib.sha256(raw).hexdigest()!=digest:
            raise ValueError('wrong RAM size or provenance hash')
        frame=Frame();arr=(ctypes.c_uint8*len(raw)).from_buffer_copy(raw)
        if lib.wf1989_assemble_sprite_ram(arr,len(raw),int(flipped),ctypes.byref(frame))!=0:
            raise ValueError('native sprite record decode failure')
        if frame.count>204:raise ValueError('invalid native output size')
        tiles=[dict(tile=x.tile,x=x.x,y=x.y,palette_bank=x.palette_bank,
                    flipx=bool(x.flipx),flipy=bool(x.flipy),record=x.record_index)
               for x in frame.parts[:frame.count]]
        result.append(dict(index=index,timestamp_us=ts,source_ram_sha256=digest,
             enabled_records=frame.enabled_records,disabled_records=frame.disabled_records,
             decoded_parts=tiles,changed_since_previous=(digest!=last_hash)))
        last_index=index;last_us=ts;last_hash=digest
    timeline={'schema':1,'source_game':'wwfsstaru7','capture_variant':obj['capture_variant'],
      'ram_start':'0x100000','sprite_record_bytes':10,'total_frames':len(result),
      'frame_time_source':'manifest_claim_not_independently_verified',
      'actor_identities_assigned':False,'authentic_pose_certified':False,
      'full_animation_certified':False,'native_gameplay_certified':False,
      'source_frame_fingerprints':[x['source_ram_sha256'] for x in result],
      'frames':result}
    output.parent.mkdir(parents=True,exist_ok=True)
    tmp=Path(tempfile.mkdtemp(prefix='swf454_',dir=output.parent))
    try:
        (tmp/'decoded_sprite_trace.json').write_text(json.dumps(timeline,indent=2))
        tmp.rename(output)
    except BaseException:
        shutil.rmtree(tmp,ignore_errors=True);raise
    return timeline

if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('--manifest',required=True);ap.add_argument('--library',required=True);ap.add_argument('--out',required=True)
    a=ap.parse_args();print(json.dumps({k:v for k,v in process(a.manifest,a.library,a.out).items() if k!='frames'},indent=2))
