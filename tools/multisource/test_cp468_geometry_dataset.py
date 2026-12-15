"""Ensure existing immutable CP447 dimensions match CP448 and CP468 tests."""
import csv
from pathlib import Path
root=Path(__file__).resolve().parents[2]
rows=list(csv.DictReader((root/'tools/multisource/CP447_geometry.csv').open()))
assert len(rows)==13
assert len({r['name'] for r in rows})==13
expected={'Hulk Hogan':(79,106),'Andre':(88,118),
 'Ultimate Warrior':(74,99),'Big Boss Man':(78,105),
 'Jake Roberts':(77,103),'Mr. Perfect':(75,101)}
for row in rows:
 if row['name'] in expected:
  assert (int(row['billed_inches']),int(row['approved_height']))==expected[row['name']]
print('CP468 CP447 approved geometry baseline PASS:',len(rows),'independent reference rows')
