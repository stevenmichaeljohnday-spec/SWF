#!/usr/bin/env python3
"""Independent sanity, determinism, and malformed TSV input tests."""
import csv
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parent.parent
source=root/'source'; output=root/'outputs'

if len(sys.argv)!=2:
    raise SystemExit('usage: test_cp502.py /path/to/c_validator')
validator=Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory(prefix='cp502-repeat-') as d:
    subprocess.run([sys.executable,str(source/'recover_role_counterparts.py'),str(source),d],check=True,capture_output=True)
    for name in ('role_counterpart_candidates.csv','move_stem_coverage.csv','overlay_orphan_audit.csv','role_counterparts_native.tsv','recovery_report.json'):
        expected=(output/name).read_bytes(); observed=(Path(d)/name).read_bytes()
        assert expected==observed,name+' nondeterministic'

candidates=list(csv.DictReader((output/'role_counterpart_candidates.csv').open()))
assert len(candidates)==846
assert len({r['actor_group'] for r in candidates})==25
assert len({r['move_stem'] for r in candidates})==144
assert sum(r['name_rule']=='in_to_perform' for r in candidates)==144
assert sum(r['frame_counts_equal']=='true' for r in candidates)==229
assert all(r['role_confirmed_from_animation']=='false' and r['frame_timing_synchronised']=='false' and r['cross_wrestler_pair_confirmed']=='false' for r in candidates)
orphans=list(csv.DictReader((output/'overlay_orphan_audit.csv').open()))
assert len(orphans)==107
assert sum(r['resolution_status']=='casefold_same_group_name_candidate' for r in orphans)==5
assert sum(r['resolution_status']=='absent_exact_or_casefold_base' for r in orphans)==102
report=json.loads((output/'recovery_report.json').read_text())
assert report['source_sha256']==hashlib.sha256((source/'retro_move_factory_source_sequences.csv').read_bytes()).hexdigest()
payload=(output/'role_counterparts_native.tsv').read_bytes()
assert subprocess.run([str(validator),str(output/'role_counterparts_native.tsv')],capture_output=True).returncode==0
lines=payload.splitlines(keepends=True)
mutations={
 'truncated': b''.join(lines[:-1]),
 'duplicate': b''.join([lines[0],lines[0],*lines[2:]]),
 'bad-id':b''.join([b'9999'+lines[0][1:],*lines[1:]]),
 'bad-index':b''.join([lines[0].replace(b'\t',b'\t99999\t',1),*lines[1:]]),
 'invalid-equal':b''.join([lines[0][:-2]+(b'0' if lines[0][-2:-1]==b'1' else b'1')+b'\n',*lines[1:]]),
 'empty-field':b''.join([lines[0].replace(b'\t',b'\t\t',1),*lines[1:]]),
 'extra-column':b''.join([lines[0][:-1]+b'\t5\n',*lines[1:]]),
 'long-line':b'9'*512+b'\n'+b''.join(lines[1:]),
 'negative':b''.join([b'-'+lines[0],*lines[1:]])}
with tempfile.TemporaryDirectory(prefix='cp502-corrupt-') as d:
    for name,data in mutations.items():
        path=Path(d)/name;path.write_bytes(data)
        run=subprocess.run([str(validator),str(path)],capture_output=True)
        assert run.returncode != 0, name
print('SWF_CP502_NAME_ROLE_TEST_PASS candidates=846 groups=25 stems=144 malformed_cases='+str(len(mutations)))
