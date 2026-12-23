#!/usr/bin/env python3
"""Native C11 frame deltas through ctypes; does not label wrestler moves."""
import argparse,ctypes,json,sys
from pathlib import Path
from cp455_validate_capture import validate
N=102;COL=384
class Delta(ctypes.Structure):
 _fields_=[('changed_record_indices',ctypes.c_uint16*N),('changed_palette_indices',ctypes.c_uint16*COL),
          ('changed_records',ctypes.c_uint16),('changed_palette_entries',ctypes.c_uint16),
          ('enabled_records_previous',ctypes.c_uint16),('enabled_records_current',ctypes.c_uint16),
          ('enabled_state_transitions',ctypes.c_uint16),('sprite_padding_changed',ctypes.c_uint8),
          ('complete_source_only',ctypes.c_uint8)]
def run(folder,library):
 root=Path(folder);base=validate(root)
 dll=ctypes.CDLL(str(Path(library).resolve()))
 dll.swf455_compare_frames.argtypes=[ctypes.c_void_p,ctypes.c_size_t,ctypes.c_void_p,ctypes.c_size_t,
 ctypes.c_void_p,ctypes.c_size_t,ctypes.c_void_p,ctypes.c_size_t,ctypes.POINTER(Delta)]
 dll.swf455_compare_frames.restype=ctypes.c_int
 deltas=[]
 for i in range(1,base['total_frames']):
  def arr(kind,j):return ctypes.create_string_buffer((root/f'{kind}_{j:06d}.bin').read_bytes())
  a,b=arr('sprite',i-1),arr('sprite',i)
  c,d=arr('palette',i-1),arr('palette',i)
  z=Delta()
  rc=dll.swf455_compare_frames(a,1024,c,768,b,1024,d,768,ctypes.byref(z))
  if rc:raise ValueError('Clang frame-delta call rejected captured source')
  deltas.append({'from':i-1,'to':i,'elapsed_us':base['frames'][i]['timestamp_us']-base['frames'][i-1]['timestamp_us'],
   'changed_records':z.changed_records,'changed_record_indices':list(z.changed_record_indices[:z.changed_records]),
   'enabled_records':z.enabled_records_current,'enabled_transitions':z.enabled_state_transitions,
   'changed_palette_words':z.changed_palette_entries,'changed_palette_indices':list(z.changed_palette_indices[:z.changed_palette_entries]),
   'padding_changed':bool(z.sprite_padding_changed)})
 return {'source':'wwfsstaru7','capture_sha256':base['capture_sha256'],'source_only':True,
         'automatic_identity_assignment':False,'animation_timing_certified':False,'deltas':deltas}
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('capture');ap.add_argument('--library',required=True);ap.add_argument('--out',required=True)
 a=ap.parse_args();r=run(a.capture,a.library)
 p=Path(a.out)
 if p.exists():raise ValueError('output already exists')
 p.write_text(json.dumps(r,indent=2)+'\n');print('CP455 source-only',len(r['deltas']),'frame deltas')
