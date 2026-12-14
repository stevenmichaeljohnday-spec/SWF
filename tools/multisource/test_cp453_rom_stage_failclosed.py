import sys,tempfile,zipfile
from pathlib import Path
root=Path(__file__).resolve().parent
if not (root/'wf1989_rom_stage.py').exists():root=root.parent/'src'
sys.path.insert(0,str(root))
from wf1989_rom_stage import stage
with tempfile.TemporaryDirectory() as d:
 root=Path(d);archive=root/'fake.zip'
 with zipfile.ZipFile(archive,'w') as z:z.writestr('c951.114',b'not a verified rom')
 try:stage(archive,root/'missing.so',root/'out')
 except ValueError as e:
  assert 'SHA256' in str(e)
 else:raise AssertionError('accepted unverified ROM')
 assert not (root/'out').exists()
 print('CP453 ROM intake fail-closed on unauthorized/unverified source PASS')
