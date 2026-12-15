#!/usr/bin/env python3
"""CP501 regression/negative tests independent of the source extraction."""
import csv
import pathlib
import subprocess
import sys
import tempfile

root = pathlib.Path(__file__).resolve().parents[1]
exe = pathlib.Path(sys.argv[1])
with (root/'outputs'/'overlay_pair_candidates.csv').open(newline='') as f:
    rows = list(csv.DictReader(f))
with (root/'outputs'/'aligned_source_frame_geometry.csv').open(newline='') as f:
    aligned = list(csv.DictReader(f))
with (root/'outputs'/'overlay_without_exact_base.csv').open(newline='') as f:
    missing = list(csv.DictReader(f))
assert len(rows) == 4302 and len(aligned) == 36518 and len(missing) == 107
assert sum(r['frame_count_alignment'] == 'same_frame_count' for r in rows) == 4008
assert sum(r['declared_speed_equal'] == 'true' for r in rows) == 4030
assert all(r['attacker_recipient_pairing_verified']=='false' for r in rows)
assert all(r['original_effective_frame_timing_verified']=='false' for r in rows)
records = (root/'outputs'/'pairs_native.tsv').read_text().splitlines()
assert len(records) == 4302
ok = subprocess.run([str(exe), str(root/'outputs'/'pairs_native.tsv')],capture_output=True,text=True)
assert ok.returncode == 0 and 'SWF_CP501_NATIVE_OVERLAY_INDEX_PASS' in ok.stdout,ok.stderr
with tempfile.TemporaryDirectory() as directory:
    for name,first in {
       'bad-index': '9'+records[0][1:],
       'bad-flag': '\t'.join(records[0].split('\t')[:7]+['0',records[0].split('\t')[8]]),
       'bad-unsigned': '-1'+records[0][1:],
       'overflow': '42949672960'+records[0][1:],
       'duplicate-overlay': '\t'.join(['1']+records[0].split('\t')[1:]),
       'truncated': records[0][:-3],
    }.items():
        path = pathlib.Path(directory)/(name+'.tsv')
        path.write_text(first+'\n'+'\n'.join(records[1:])+'\n')
        result=subprocess.run([str(exe),str(path)],capture_output=True,text=True)
        assert result.returncode != 0,name
print('SWF_CP501_TEST_PASS 4302 pairs, 36518 ordinal links, 6 malformed-input rejections; no move-actor semantics inferred')
