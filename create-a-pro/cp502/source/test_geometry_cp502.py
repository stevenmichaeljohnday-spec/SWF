#!/usr/bin/env python3
"""Independent frame-geometry provenance tests, no frame timing inference."""
import collections
import csv
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parent.parent
source=root/'source';output=root/'outputs'
report=json.loads((output/'frame_geometry_report.json').read_text())
assert report['input_source_frame_crosswalk_sha256']==hashlib.sha256((source/'CP481_source_frame_crosswalk.csv').read_bytes()).hexdigest()
assert report['source_frame_geometry_hash']==hashlib.sha256((output/'candidate_source_frame_geometry.csv').read_bytes()).hexdigest()
with tempfile.TemporaryDirectory() as d:
    subprocess.run([sys.executable,str(source/'attach_frame_geometry.py'),
       str(source/'CP481_source_frame_crosswalk.csv'),str(output/'role_counterpart_candidates.csv'),d],
       check=True,capture_output=True)
    for name in ('candidate_source_frame_geometry.csv','frame_geometry_report.json'):
        assert (Path(d)/name).read_bytes()==(output/name).read_bytes(),name
candidates=list(csv.DictReader((output/'role_counterpart_candidates.csv').open()))
rows=collections.defaultdict(list)
with (output/'candidate_source_frame_geometry.csv').open() as f:
    for row in csv.DictReader(f):
        rows[(int(row['candidate_index']),row['role_name_hint'])].append(row)
assert len(rows)==1692
count=0;single=0
for i,r in enumerate(candidates):
    for role,source_id,expected in (
        ('in',r['recipient_sprite_id'],r['recipient_frames']),
        ('counterpart',r['performer_sprite_id'],r['performer_frames'])):
        frames=rows[(i,role)]
        assert len(frames)==int(expected)
        assert [int(v['ordinal']) for v in frames]==list(range(len(frames)))
        assert {v['sprite_id'] for v in frames}=={source_id}
        assert {v['actor_group'] for v in frames}=={r['actor_group']}
        assert all(0<int(v['canvas_w'])<=10000 and 0<int(v['canvas_h'])<=10000 for v in frames)
        count+=len(frames)
        single+=sum(v['potential_placeholder_1x1']=='true' for v in frames)
assert count==11541 and single==116
print(f'SWF_CP502_SOURCE_FRAME_GEOMETRY_PASS frames={count} source_sprites={len(rows)} one_by_one_rectangles={single}')
