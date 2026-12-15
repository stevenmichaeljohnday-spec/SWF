#!/usr/bin/env python3
"""Independent CI checks of repository snapshot, no donor-source needed."""
import csv
import subprocess
import sys
import tempfile
from pathlib import Path

if len(sys.argv)!=3:
    raise SystemExit('usage: test_ci_cp502.py validator output_dir')
binary=Path(sys.argv[1]).resolve();out=Path(sys.argv[2]).resolve()
rows=list(csv.DictReader((out/'role_counterpart_candidates.csv').open()))
assert len(rows)==846
assert len({r['actor_group'] for r in rows})==25
assert len({r['move_stem'] for r in rows})==144
assert sum(r['name_rule']=='in_to_perform' for r in rows)==144
assert sum(r['frame_counts_equal']=='true' for r in rows)==229
assert all(r['role_confirmed_from_animation']=='false' and r['frame_timing_synchronised']=='false' and r['cross_wrestler_pair_confirmed']=='false' for r in rows)
text=(out/'role_counterparts_native.tsv').read_text()
lines=text.splitlines(keepends=True)
assert len(lines)==len(rows)
for idx,(row,line) in enumerate(zip(rows,lines)):
    expect='\t'.join((str(idx),row['recipient_sprite_id'],row['performer_sprite_id'],
               row['recipient_frames'],row['performer_frames'],
               '1' if row['name_rule']=='in_to_perform' else '0',
               '1' if row['frame_counts_equal']=='true' else '0'))+'\n'
    assert line==expect,idx
assert subprocess.run([str(binary),str(out/'role_counterparts_native.tsv')],capture_output=True).returncode==0
mutations=[text[:-1],text.replace('\t','\t\t',1),'bad\n'+text,
           '99999'+text[1:],lines[0]+lines[0]+''.join(lines[2:]),
           '9'*1000+'\n'+''.join(lines[1:])]
with tempfile.TemporaryDirectory() as d:
    for i,s in enumerate(mutations):
        p=Path(d)/str(i);p.write_text(s)
        assert subprocess.run([str(binary),str(p)],capture_output=True).returncode != 0,i
# Exact original texture geometry export is retained in a deterministic gzip blob.
import gzip
import hashlib
import json
from io import StringIO
summary=json.loads((out/'frame_geometry_report.json').read_text())
raw=gzip.decompress((out/'candidate_source_frame_geometry.csv.gz').read_bytes())
assert hashlib.sha256(raw).hexdigest()==summary['source_frame_geometry_hash']
with StringIO(raw.decode('utf8')) as geo:
    reader=csv.DictReader(geo)
    geometry_rows=0
    one_by_one=0
    sprite_ids=set()
    seen=__import__('collections').defaultdict(list)
    for fr in reader:
        geometry_rows+=1
        index=int(fr['candidate_index'])
        assert 0<=index<len(rows)
        r=rows[index]
        key=(index,fr['role_name_hint'])
        assert fr['actor_group']==r['actor_group']
        assert fr['sprite_id']==r['recipient_sprite_id' if key[1]=='in' else 'performer_sprite_id']
        sprite_ids.add(int(fr['sprite_id']))
        seen[key].append(int(fr['ordinal']))
        one_by_one+=(fr['potential_placeholder_1x1']=='true')
    assert geometry_rows==summary['source_frame_rows']==11541
    assert one_by_one==summary['source_frame_1x1_rows']==116
    assert len(sprite_ids)==summary['unique_source_sprites']==1692
    assert len(seen)==1692
    for key,ords in seen.items():
        assert ords==list(range(len(ords))),key
assert summary['verified_frame_timing']==False
assert summary['verified_paired_role_animation']==False
print('SWF_CP502_CI_CATALOGUE_PASS pairs=846 groups=25 stems=144 malformed=6 geometry=11541')
