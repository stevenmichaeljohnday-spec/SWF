#!/usr/bin/env python3
"""Compare native C RGBA pixel output with independent CP499 source compositor.
Runs only after original source pack generation and native renderer.
"""
from __future__ import annotations
import hashlib,json,sys
from pathlib import Path
from PIL import Image
HERE=Path(__file__).resolve().parent
ROOT=HERE.parent
rooms=tuple(sorted(p.name.split('_frame0_source_composite_PROVISIONAL.png')[0] for p in (ROOT/'previews').glob('*_frame0_source_composite_PROVISIONAL.png') if (HERE/'scenes'/(p.name.split('_frame0_source_composite_PROVISIONAL.png')[0]+'.native.rgba')).exists()))
reports=[]
for room in rooms:
    original=ROOT/'previews'/f'{room}_frame0_source_composite_PROVISIONAL.png'
    raw=HERE/'scenes'/f'{room}.native.rgba'
    assert original.is_file() and raw.is_file()
    with Image.open(original) as src:
        img=src.convert('RGBA')
        observed=raw.read_bytes()
        expected=img.tobytes()
        assert len(observed)==len(expected)
        mismatches=0 if observed==expected else sum(1 for a,b in zip(observed,expected) if a!=b)
        # independent computed reference hash, not a hardcoded claim
        assert observed==expected, f'{room}: {mismatches} channel mismatches'
        result={'room':room,'image_dimensions':list(img.size),'pixel_total':img.width*img.height,'pixel_match_percent':100.0,
                'differing_channels':mismatches,'native_rgba_sha256':hashlib.sha256(observed).hexdigest(),
                'reference_rgba_sha256':hashlib.sha256(expected).hexdigest(),
                'comparison_basis':'CP499 reference source composite, not original running RetroMania'}
        reports.append(result)
        print('SWF_CP499_NATIVE_PIXEL_EQUIVALENCE_PASS',room,img.size,'pixels',img.width*img.height)
(HERE/'native_pixel_comparison.json').write_text(json.dumps({'results':reports},indent=2)+'\n')
