#!/usr/bin/env python3
import argparse,subprocess,tempfile
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('binary',type=Path);p.add_argument('records',type=Path);a=p.parse_args()
source=a.records.read_text().splitlines(keepends=True);assert len(source)==846
with tempfile.TemporaryDirectory() as d:
 f=Path(d)/'mutated.tsv'
 # Each test changes one independent trust boundary, including totals, index, held-frame constraints and a role claim.
 mutations=[(0,0,'3'),(0,1,'-1'),(0,2,source[0].split('\t')[1]),(0,3,'0'),(0,5,'9999'),(0,7,'9999'),(0,9,'-1'),(0,11,'9999'),(0,12,'9999'),(0,13,'1'),(0,14,'1'),(0,6,'9999')]
 for row,col,val in mutations:
  rows=source.copy();fields=rows[row].strip().split('\t');fields[col]=val;rows[row]='\t'.join(fields)+'\n';f.write_text(''.join(rows))
  r=subprocess.run([str(a.binary),str(f)],capture_output=True)
  assert r.returncode!=0,(row,col,r.stdout,r.stderr)
 for altered in (''.join(source[:-1]),''.join(source)+'\n',''.join(source).replace('\t',' ',1)):
  f.write_text(altered);assert subprocess.run([str(a.binary),str(f)],capture_output=True).returncode!=0
print('SWF_CP503_MUTATION_REJECTION_PASS cases=15')
