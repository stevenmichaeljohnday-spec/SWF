#!/usr/bin/env python3
import argparse,json,csv,hashlib
from pathlib import Path
from PIL import Image
ap=argparse.ArgumentParser();ap.add_argument('--root',required=True);ap.add_argument('--original',required=True);args=ap.parse_args()
root=Path(args.root);origin=Path(args.original)
report=json.loads((root/'approved_geometry_conversion_report.json').read_text())
assert report['sheet_count']==846 and report['source_frame_count']==11541
rows=json.loads((root/'approved_physical_geometry_source_order/approved_geometry_source_order_manifest.json').read_text())
assert len(rows)==846 and sum(len(r['frames']) for r in rows)==11541
seen=set();verified=0;hashes=0
for idx,row in enumerate(rows):
 name=row['file'];assert name not in seen;seen.add(name)
 group=row['actor_group'];assert group in report['per_group']
 # check each output exists, dimensionality and alpha isolation, and sample original frame bytes on sampled sheets.
 path=root/'approved_physical_geometry_source_order'/name
 with Image.open(path) as im:
  assert im.mode=='RGBA' and im.size==(1792,row['height'])
  if idx%20==0:
   original=Image.open(origin/name).convert('RGBA')
   for f in (row['frames'][0],row['frames'][-1]):
    x=f['x'];y=f['y']
    tile=im.crop((x,y,x+224,y+224));bbox=tile.getchannel('A').getbbox()
    assert bbox==tuple(f['visible_bbox']) if f['visible_bbox'] else bbox is None
    assert bbox is None or (0<bbox[0] and 0<bbox[1] and bbox[2]<224 and bbox[3]<224)
    verified+=1
    # exact source hash regenerated from original at mapped frame cell
    sx=x//224*140;sy=y//224*140
    raw=original.crop((sx,sy,sx+140,sy+140)).tobytes()
    assert hashlib.sha256(raw).hexdigest()==f['original_rgba_sha256']
    hashes+=1
assert set(report['per_group'])=={r['actor_group'] for r in rows}
print('SWF508_APPROVED_BATCH_PASS','sheets',len(rows),'frames',report['source_frame_count'],'sampled_tiles',verified,'source_hashes',hashes)
