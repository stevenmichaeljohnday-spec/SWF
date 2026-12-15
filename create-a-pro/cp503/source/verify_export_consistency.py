#!/usr/bin/env python3
"""Independent public-output consistency audit. No proprietary donor textures required."""
import argparse,csv,collections,hashlib,json,re,gzip,io
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('out',type=Path);a=p.parse_args();root=a.out
report=json.loads((root/'audit_report.json').read_text());frame_bytes=((root/'source_pixel_frame_evidence.csv').read_bytes() if (root/'source_pixel_frame_evidence.csv').exists() else gzip.open(root/'source_pixel_frame_evidence.csv.gz','rb').read());F=list(csv.DictReader(io.StringIO(frame_bytes.decode('utf8'))));S=list(csv.DictReader((root/'source_pixel_candidate_summary.csv').open(newline='')))
assert len(F)==11541 and len(S)==846
assert {int(x['candidate_index']) for x in S}==set(range(846))
agg=collections.defaultdict(lambda:collections.defaultdict(list));ids=collections.defaultdict(set);hashes=set()
for r in F:
 idx=int(r['candidate_index']);role=r['role_name_hint'];assert role in ('in','counterpart')
 assert re.fullmatch(r'[0-9a-f]{64}',r['rgba_canvas_sha256']);hashes.add(r['rgba_canvas_sha256'])
 bb=[int(r['visible_bbox_'+i]) for i in ('x0','y0','x1','y1')]
 nonzero=int(r['nontransparent_pixels']);opaque=int(r['opaque_pixels'])
 assert 0<=opaque<=nonzero<=19600
 if nonzero==0:assert bb==[-1]*4 and r['source_pixel_blank']=='1'
 else:assert 0<=bb[0]<bb[2]<=140 and 0<=bb[1]<bb[3]<=140 and r['source_pixel_blank']=='0'
 assert r['confirmed_real_source_pixels']=='1'
 ids[(idx,role)].add(int(r['sprite_id']));agg[idx][role].append(r)
assert len(ids)==2*846 and all(len(v)==1 for v in ids.values())
rows=[]
for s in S:
 idx=int(s['candidate_index']);r=agg[idx];assert set(r)=={'in','counterpart'}
 for role,count,visible,held in [('in','in_frames','in_visible_frames','in_repeated_adjacent_frames'),('counterpart','out_frames','out_visible_frames','out_repeated_adjacent_frames')]:
  frames=r[role];frames.sort(key=lambda x:int(x['ordinal']))
  assert [int(f['ordinal']) for f in frames]==list(range(len(frames)))
  assert len(frames)==int(s[count]);assert sum(f['source_pixel_blank']=='0' for f in frames)==int(s[visible])
  assert sum(int(f['pixel_holds_previous_frame']) for f in frames)==int(s[held])
  assert frames[0]['pixel_holds_previous_frame']=='0'
  assert all(int(frames[i]['pixel_holds_previous_frame'])==int(frames[i]['rgba_canvas_sha256']==frames[i-1]['rgba_canvas_sha256']) for i in range(1,len(frames)))
 assert sum(f['source_pixel_blank']=='1' for frames in r.values() for f in frames)==int(s['pixel_blank_frames'])
 assert len({f['rgba_canvas_sha256'] for frames in r.values() for f in frames})==int(s['unique_pixel_frame_hashes'])
 assert s['role_authentication']==s['timing_authentication']=='0'
 assert int(s['source_frames_verified'])==sum(len(f) for f in r.values())
 rows.append('\t'.join(s[k] for k in ['candidate_index','in_sprite_id','out_sprite_id','in_frames','out_frames','in_visible_frames','out_visible_frames','in_repeated_adjacent_frames','out_repeated_adjacent_frames','source_placeholder_1x1','pixel_blank_frames','unique_pixel_frame_hashes','source_frames_verified','role_authentication','timing_authentication'])+'\n')
assert ''.join(rows)==(root/'pixel_validation_native.tsv').read_text()
for filename,key in [('source_pixel_frame_evidence.csv','source_pixel_evidence_sha256'),('source_pixel_candidate_summary.csv','candidate_pixel_summary_sha256'),('pixel_validation_native.tsv','native_tsv_sha256')]:
 assert hashlib.sha256(frame_bytes if filename=='source_pixel_frame_evidence.csv' else (root/filename).read_bytes()).hexdigest()==report[key]
assert len(hashes)==report['unique_cropped_canvas_sha256']==10578
assert report['source_frame_records']==11541 and report['blank_source_frame_records']==116 and report['adjacent_duplicate_frame_records']==149
print('SWF_CP503_PUBLIC_PIXEL_CROSSCHECK_PASS frames=11541 candidates=846 hashes=10578 source_blank=116')
