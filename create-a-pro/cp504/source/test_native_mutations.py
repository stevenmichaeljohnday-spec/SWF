#!/usr/bin/env python3
"""CP504 native invalid-input regression tests, including aggregate-tampering."""
import pathlib,subprocess,sys,tempfile
bin=pathlib.Path(sys.argv[1]);original=pathlib.Path(sys.argv[2]).read_text()
assert subprocess.run([str(bin),sys.argv[2]],capture_output=True).returncode==0
lines=original.splitlines(True)
mutations=[]
for column,value in [(0,'1'),(1,'-1'),(2,'-1'),(3,'0'),(5,'99999'),(7,'99999'),(9,'99999'),(11,'99999'),(13,'0'),(14,'1'),(15,'1'),(16,'1')]:
 bad=lines.copy();fields=bad[0].rstrip('\n').split('\t');fields[column]=value;bad[0]='\t'.join(fields)+'\n';mutations.append(''.join(bad))
mutations+=[original+'0\t0\n',''.join(lines[:-1]),original.replace('\t',' ',1),''.join(lines[:1])+('x'*600)+'\n'+''.join(lines[1:])]
with tempfile.TemporaryDirectory() as folder:
 for i,mutation in enumerate(mutations):
  f=pathlib.Path(folder)/f'{i}.tsv';f.write_text(mutation)
  proc=subprocess.run([str(bin),str(f)],capture_output=True)
  assert proc.returncode!=0,(i,proc.stdout,proc.stderr)
print(f'SWF_CP504_NATIVE_MUTATION_TESTS_PASS corrupt_cases={len(mutations)}')
