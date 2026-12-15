#!/usr/bin/env python3
"""Independently compare actual CP488 sourced clip rates to native sampler ticks;
not a check of RetroMania's runtime image_speed or paired move correctness."""
import argparse,csv,ctypes,json,math,collections
from pathlib import Path
TICKS=(0,1,2,3,4,5,6,7,8,9,10,12,15,20,30,45,59)
class Rate(ctypes.Structure):
 _fields_=[('frame_count',ctypes.c_uint32),('source_speed',ctypes.c_double),('speed_type',ctypes.c_uint32)]
def main():
 ap=argparse.ArgumentParser();ap.add_argument('--lib',required=True);ap.add_argument('--index',required=True);ap.add_argument('--traces',required=True);a=ap.parse_args()
 lib=ctypes.CDLL(a.lib);fn=lib.swf509_sample_default
 fn.argtypes=[ctypes.POINTER(Rate),ctypes.c_uint64,ctypes.c_double,ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int
 with open(a.index, newline='') as f:rows=list(csv.DictReader(f))
 with open(a.traces,newline='') as f:traces=list(csv.DictReader(f))
 assert len(rows)==len(traces)==1692
 checked=0;out_of_range=0;rate_modes=collections.Counter()
 for row,trace in zip(rows,traces):
  assert int(row['candidate_index'])==int(trace['candidate_index'])
  assert int(row['lane'])==int(trace['lane'])
  assert int(row['original_sprite_id'])==int(trace['original_sprite_id'])
  mode=0 if row['speed_mode']=='frames_per_second' else 1
  if mode==1:assert row['speed_mode']=='frames_per_game_frame'
  rate=Rate(int(row['source_frames']),float(row['original_source_speed']),mode)
  rate_modes[mode]+=1
  for tick in TICKS:
   result=ctypes.c_uint32(0xDEADBEEF)
   code=fn(ctypes.byref(rate),tick,60.0,ctypes.byref(result))
   expectation=trace[f'tick_{tick:02d}']
   if expectation=='OUT_OF_SOURCE_RANGE':
    assert code==1,(row,tick,code,expectation)
    out_of_range+=1
   else:assert code==0 and result.value==int(expectation),(row,tick,code,result.value,expectation)
   checked+=1
 print('SWF509_REAL_SOURCE_CPPYTHON_NATIVE_TRACE_PASS',checked,'ticks',out_of_range,'out_of_source','mode_counts',dict(rate_modes))
if __name__=='__main__':main()
