from pathlib import Path
import hashlib,json,sys,tempfile,zipfile
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'source'))
from restore_cp482 import restore
with tempfile.TemporaryDirectory() as d:
 p=Path(d);original=p/'test.zip'
 with zipfile.ZipFile(original,'w') as z:z.writestr('CP482/private/data.win',b'FORM'+b'0'*64)
 data=original.read_bytes();parts=[]
 for i,blob in enumerate([data[:40],data[40:90],data[90:]]):
  name=f'source_{i+1:02}_of_03.part'
  (p/name).write_bytes(blob)
  parts.append(dict(name=f'source_{i+1:02}.part',size=len(blob),sha256=hashlib.sha256(blob).hexdigest()))
 manifest=p/'manifest.json';manifest.write_text(json.dumps(dict(parts=parts,archive_sha256=hashlib.sha256(data).hexdigest())))
 restored=p/'restored.zip';restore(p,manifest,restored)
 assert restored.read_bytes()==data
 (p/'source_02_of_03.part').write_bytes(b'BROKEN')
 try:restore(p,manifest,p/'should-not-exist.zip')
 except ValueError:pass
 else:raise AssertionError('tampered part was not rejected')
 assert not (p/'should-not-exist.zip').exists()
 print('SWF_CP482_RESTORE_TAMPER_REJECTION_PASS')
