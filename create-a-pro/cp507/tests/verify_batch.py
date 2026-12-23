#!/usr/bin/env python3
"""Check CP507 reference batch is full-frame, source-indexed, and deterministic."""
import argparse,ctypes,hashlib,json
from pathlib import Path
from PIL import Image
from collections import Counter
class Layout(ctypes.Structure):
 _fields_=[('source_w',ctypes.c_uint32),('source_h',ctypes.c_uint32),('canvas_w',ctypes.c_uint32),('canvas_h',ctypes.c_uint32),('scale_q16',ctypes.c_uint32),('source_pivot_x',ctypes.c_int32),('source_pivot_y',ctypes.c_int32),('canvas_pivot_x',ctypes.c_int32),('canvas_pivot_y',ctypes.c_int32)]
def main():
 ap=argparse.ArgumentParser();ap.add_argument('--library',required=True);ap.add_argument('--original',required=True);ap.add_argument('--converted',required=True);args=ap.parse_args()
 root=Path(args.original);dest=Path(args.converted);orig=json.loads((root/'source_sheets.json').read_text())['sheets']
 manifest=json.loads((dest/'proposed_geometry_manifest.json').read_text());recs=json.loads((dest/'source_order_geometry_104px'/'geometry_source_ordinal_manifest.json').read_text())
 assert len(orig)==len(recs)==manifest['generated_animation_sheets']==846
 lib=ctypes.CDLL(args.library);fn=lib.swf507_transform_rgba;fn.argtypes=[ctypes.c_void_p,ctypes.c_size_t,ctypes.c_void_p,ctypes.c_size_t,ctypes.POINTER(Layout)];fn.restype=ctypes.c_int
 samples=frames=0;actors=set()
 for s,t in zip(orig,recs):
  assert s['file']==t['file'] and s['candidate']==t['source_candidate'] and s['source_stem']==t['source_stem']
  actors.add(s['actor_group']);ins=Image.open(root/s['file']).convert('RGBA');out=Image.open(dest/'source_order_geometry_104px'/t['file']).convert('RGBA')
  assert out.size==(ins.width//140*192,ins.height//140*192)
  assert len(t['frames'])==len(s['frame_layout']);frames+=len(s['frame_layout'])
  # Each move: first/middle/last, on both lanes if present.
  for lane in (0,1):
   fs=[x for x in s['frame_layout'] if x['lane']==lane]
   if not fs:continue
   for f in {0,len(fs)//2,len(fs)-1}:
    x=fs[f];ox=x['x']//140*192;oy=x['y']//140*192
    source=ins.crop((x['x'],x['y'],x['x']+140,x['y']+140)).tobytes()
    assert hashlib.sha256(source).hexdigest()==x['sha256']
    buf=ctypes.create_string_buffer(192*192*4)
    p=Layout(140,140,192,192,t['scale_q16'],60,124,96,160)
    assert fn(source,len(source),buf,len(buf),ctypes.byref(p))
    converted=out.crop((ox,oy,ox+192,oy+192)).tobytes()
    assert converted==buf.raw,(s['file'],x['lane'],x['ordinal'])
    samples+=1
 assert frames==11541 and len(actors)==25
 print('SWF507_FULL_LIBRARY_STRUCTURE_PASS sheets=846 frames=11541 actors=25 verified_independent_frame_renders='+str(samples))
if __name__=='__main__':main()
