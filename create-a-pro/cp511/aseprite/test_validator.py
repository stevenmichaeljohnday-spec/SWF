#!/usr/bin/env python3
"""Pure contract unit tests; these are not Aseprite executable smoke tests."""
import json
from tempfile import TemporaryDirectory
from pathlib import Path
from PIL import Image
from check_roundtrip import check
MASTER=Path(__file__).with_name('approved_Bulldog_master.png')
with TemporaryDirectory(prefix='swf-aseprite-contract-') as tmp:
    d=Path(tmp)
    a=Image.open(MASTER).convert('RGBA')
    a.save(d/'roundtrip.png')
    a.save(d/'atlas.png')
    (d/'atlas.json').write_text(json.dumps({'frames':{'master':{'frame':{'x':0,'y':0,'w':52,'h':94}}}}))
    check(MASTER,d/'roundtrip.png',d/'atlas.png',d/'atlas.json')
    bad=a.copy()
    x,y=next((x,y) for y in range(a.height) for x in range(a.width) if a.getpixel((x,y))[3]==255)
    px=list(bad.getpixel((x,y)));px[0]^=1;bad.putpixel((x,y),tuple(px))
    bad.save(d/'roundtrip.png')
    try:check(MASTER,d/'roundtrip.png',d/'atlas.png',d/'atlas.json')
    except AssertionError as e:assert 'Pixels changed' in str(e)
    else:raise AssertionError('Negative PNG mutation undetected')
print('PASS: positive and modified-pixel negative contract unit tests')
