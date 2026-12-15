#!/usr/bin/env python3
"""No commercial art required: verify all 25 approved calibration profiles and native two-axis mapping."""
import csv,ctypes,sys
from pathlib import Path
root=Path(__file__).resolve().parents[1]
rows=list(csv.DictReader((root/'assets/approved_25_geometry.csv').open()))
assert len(rows)==25 and len({r['group'] for r in rows})==25
class Layout(ctypes.Structure):
 _fields_=[('w',ctypes.c_uint32),('h',ctypes.c_uint32),('W',ctypes.c_uint32),('H',ctypes.c_uint32),('sx',ctypes.c_uint32),('sy',ctypes.c_uint32),('px',ctypes.c_int32),('py',ctypes.c_int32),('qx',ctypes.c_int32),('qy',ctypes.c_int32)]
lib=ctypes.CDLL(str(root/'build/libswf508_geometry.so'));fn=lib.swf508_transform_rgba
fn.argtypes=[ctypes.c_void_p,ctypes.c_size_t,ctypes.c_void_p,ctypes.c_size_t,ctypes.POINTER(Layout)];fn.restype=ctypes.c_int
src=bytearray(140*140*4)
for y in range(140):
 for x in range(140):
  at=(y*140+x)*4;src[at:at+4]=bytes([x,y,77,255])
src=bytes(src)
for row in rows:
 a,b,c,d=(int(row[k]) for k in ('source_width','source_height','target_width','target_height'))
 assert min(a,b,c,d)>0 and max(a,b,c,d)<140
 qx=round(c/a*65536);qy=round(d/b*65536)
 l=Layout(140,140,224,224,qx,qy,60,124,112,180)
 dst=ctypes.create_string_buffer(224*224*4)
 assert fn(src,len(src),dst,len(dst),ctypes.byref(l))
 # At the shared pivot exact source pixel must be preserved, regardless of geometry.
 at=(180*224+112)*4
 assert dst.raw[at:at+4]==bytes([60,124,77,255]),row['group']
 # At least one valid horizontal and vertical displacement maps source coordinates.
 for x,y in ((80,160),(126,175),(100,190),(112,110)):
  xx=(x-112)*65536;yy=(y-180)*65536
  def rnd(n,d):return (n+d//2)//d if n>=0 else -((-n+d//2)//d)
  sx=60+rnd(xx,qx);sy=124+rnd(yy,qy)
  exp=bytes([sx,sy,77,255]) if 0<=sx<140 and 0<=sy<140 else b'\0\0\0\0'
  assert dst.raw[(y*224+x)*4:(y*224+x)*4+4]==exp,row['group']
print('SWF508_25_APPROVED_PROFILES_SYNTHETIC_PASS')
