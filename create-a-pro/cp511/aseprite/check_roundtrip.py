#!/usr/bin/env python3
"""Pixel-perfect Aseprite roundtrip validation, including data/atlas bounds."""
import json,sys
from pathlib import Path
from PIL import Image

def check(original,roundtrip,atlas_path,metadata_path):
    a=Image.open(original).convert('RGBA')
    b=Image.open(roundtrip).convert('RGBA')
    assert a.size==(52,94) and b.size==a.size, (a.size,b.size)
    assert a.tobytes()==b.tobytes(), 'Pixels changed during Aseprite roundtrip'
    data=json.loads(Path(metadata_path).read_text())
    frames=data['frames']
    if isinstance(frames,dict): frames=list(frames.values())
    assert len(frames)==1, len(frames)
    box=frames[0]['frame']
    atlas=Image.open(atlas_path).convert('RGBA')
    crop=atlas.crop((box['x'],box['y'],box['x']+box['w'],box['y']+box['h']))
    assert crop.size==a.size, crop.size
    assert a.tobytes()==crop.tobytes(),'Atlas pixels differ from approved master'
    print('PASS: Aseprite project roundtrip & JSON atlas pixel-for-pixel match')

if __name__=='__main__':
    assert len(sys.argv)==5,'Usage: check_roundtrip.py MASTER PNG ATLAS JSON'
    check(*sys.argv[1:])
