#!/usr/bin/env python3
import argparse,subprocess,tempfile
from pathlib import Path
ap=argparse.ArgumentParser();ap.add_argument('executable');ap.add_argument('bank');ap.add_argument('out');a=ap.parse_args()
out=Path(a.out);out.mkdir(parents=True,exist_ok=True)
head='SWF506I1\t1\n';good='synthetic\tExample\t0\t100\t101\t2\t2\n'
def run(content,expect):
 path=out/'candidate.tsv';path.write_text(content)
 p=subprocess.run([a.executable,a.bank,str(path)],capture_output=True,text=True)
 assert (p.returncode==0)==expect,(p.returncode,p.stdout,p.stderr,repr(content))
run(head+good,True)
cases=[
 'BADMAGIC\t1\n'+good,'SWF506I1\t0\n'+good,'SWF506I1\t2\n'+good,
 head+good+'EXTRA\n',head+good[:-1],
 head+good.replace('synthetic',''),head+good.replace('Example',''),
 head+good.replace('\t100\t','\t999\t'),head+good.replace('\t101\t','\t999\t'),
 head+good.replace('\t2\t2\n','\t3\t2\n'),head+good.replace('\t2\t2\n','\t2\t3\n'),
 head+good.replace('Example','Example\tUnexpected'),head+good.replace('\t0\t','\t9999\t'),
 head+good.replace('\t2\t2\n','\t-2\t2\n')]
for c in cases:run(c,False)
print(f'SWF506_INDEX_MUTATION_PASS malformed_rejected={len(cases)}')
