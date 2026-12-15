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
print('SWF_CP502_CI_CATALOGUE_PASS pairs=846 actor_groups=25 distinct_stems=144 malformed=6')
