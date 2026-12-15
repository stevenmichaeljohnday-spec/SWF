#!/usr/bin/env python3
"""Self-contained strict native schema tests; no proprietary data is required."""
import csv
import gzip
import pathlib
import subprocess
import sys
import tempfile

exe=pathlib.Path(sys.argv[1]); out=pathlib.Path(sys.argv[2]); rows=(out/'pairs_native.tsv').read_text().splitlines()
assert len(rows)==4302
assert sum(r.split('\t')[7]=='1' for r in rows)==4008
assert sum(int(r.split('\t')[3]) for r in rows if r.split('\t')[7]=='1')==36518
assert sum(r.split('\t')[8]=='1' for r in rows)==4030
result=subprocess.run([str(exe),str(out/'pairs_native.tsv')],capture_output=True,text=True)
assert result.returncode==0 and 'SWF_CP501_NATIVE_OVERLAY_INDEX_PASS' in result.stdout
with tempfile.TemporaryDirectory() as d:
    for key,bad in {
        'index': '9'+rows[0][1:],
        'badflag': '\t'.join(rows[0].split('\t')[:7]+['0',rows[0].split('\t')[8]]),
        'baduint': '-1'+rows[0][1:],
        'overflow': '42949672960'+rows[0][1:],
        'truncated': rows[0][:-3],
        'duplicate': '\t'.join(['1']+rows[0].split('\t')[1:]),
    }.items():
        p=pathlib.Path(d)/(key+'.tsv');p.write_text(bad+'\n'+'\n'.join(rows[1:])+'\n')
        assert subprocess.run([str(exe),str(p)],capture_output=True).returncode != 0,key
with gzip.open(out/'overlay_pair_candidates.csv.gz', 'rt', newline='') as f:
    pairs=list(csv.DictReader(f))
assert len(pairs)==4302
assert all(r['attacker_recipient_pairing_verified']=='false' for r in pairs)
assert all(r['original_effective_frame_timing_verified']=='false' for r in pairs)
print('SWF_CP501_CI_CATALOGUE_PASS rows=4302 aligned_frames=36518 corrupt_input=6')
