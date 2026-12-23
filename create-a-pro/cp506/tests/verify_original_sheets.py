#!/usr/bin/env python3
"""Independent original-source SHA-256 check of every pixel in exported PNG sheets."""
import argparse,csv,hashlib,json
from collections import defaultdict
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('--sheets',required=True);p.add_argument('--evidence',required=True);a=p.parse_args()
evidence={}
with open(a.evidence,newline='') as f:
 for row in csv.DictReader(f):
  key=(int(row['candidate_index']),0 if row['role_name_hint']=='in' else 1,int(row['ordinal']))
  if key in evidence:raise ValueError('duplicate CP503 evidence')
  evidence[key]=row['rgba_canvas_sha256']
root=Path(a.sheets);catalog=json.loads((root/'source_sheets.json').read_text())
assert catalog['sheet_count']==846
seen=set();checked=0
for entry in catalog['sheets']:
 im=Image.open(root/entry['file']).convert('RGBA')
 for frame in entry['frame_layout']:
  key=entry['candidate'],frame['lane'],frame['ordinal']
  assert key not in seen,('duplicate export frame',key)
  seen.add(key)
  crop=im.crop((frame['x'],frame['y'],frame['x']+140,frame['y']+140))
  digest=hashlib.sha256(crop.tobytes()).hexdigest()
  assert digest==frame['sha256']==evidence[key],('original source mismatch',key)
  checked+=1
assert checked==11541==len(evidence)==len(seen)
print(f'SWF506_INDEPENDENT_ORIGINAL_PIXEL_SHEETS_PASS sheets=846 exact_source_frames={checked}')
