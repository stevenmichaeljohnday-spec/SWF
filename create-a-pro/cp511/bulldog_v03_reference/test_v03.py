import sys,csv,json,hashlib
from pathlib import Path
from PIL import Image
r=Path(sys.argv[1]); j=json.loads((r/'reference_manifest.json').read_text()); m=r/'approved_master_bulldog_v4.png'
assert hashlib.sha256(m.read_bytes()).hexdigest()==j['master_sha256']
rows=list(csv.DictReader(open(r/'frame_manifest.csv')));assert len(rows)==74
expected={'running_powerslam':(14,13),'gorilla_press':(8,6),'delayed_vertical_suplex':(6,6),'piledriver':(11,10)}
for name,(nf,nr) in expected.items():
 for role,n in [('performer',nf),('recipient',nr)]:
  entries=[x for x in rows if x['move']==name and x['role']==role];assert len(entries)==n,(name,role,len(entries))
  digests=[]
  for rec in entries:
   path=r/rec['file'];im=Image.open(path);assert im.mode=='RGBA' and im.size==(192,192) and im.getbbox()
   digests.append(hashlib.sha256(path.read_bytes()).hexdigest())
  print(name,role,'unique',len(set(digests)),'/',len(digests))
  assert len(set(digests))>=min(3,len(digests))
assert all(x['status']=='DONOR_RETARGET_DRAFT_UNAPPROVED' for x in rows)
rates=json.loads((r/'source_authored_rates.json').read_text())['lanes'];assert len(rates)==8
assert any(x['move']=='delayed_vertical_suplex' and x['authored_source_speed_unit']=='frames_per_second' for x in rates)
assert any(x['move']=='delayed_vertical_suplex' and x['authored_source_speed_unit']=='frames_per_game_frame' for x in rates)
print('PASS: full source-derived frame counts, authored-unit preservation, identity and manifest status')
