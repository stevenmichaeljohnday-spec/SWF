#!/usr/bin/env python3
"""Verify immutable CP510 image tiers and the full source-index contract."""
import argparse
import json
import tempfile
from pathlib import Path
from sys import path
path.insert(0,str(Path(__file__).resolve().parents[1]/"src"))
from build_manifest import build
def verify(index:Path,library:Path):
    data=json.loads(index.read_text(encoding="utf-8-sig"))
    assert len(data["clips"])==846
    original,approved=set(),set()
    for clip in data["clips"]:
        for field,target in (("original_source_sheet",original),("approved_geometry_sheet",approved)):
            relative=Path(clip[field])
            assert not relative.is_absolute() and ".." not in relative.parts
            assert (library/relative).is_file(),relative
            target.add(relative)
    assert len(original)==len(approved)==846
    with tempfile.TemporaryDirectory() as d:
        assert build(index,Path(d)/"index.tsv")==(846,1692)
    print("SWF_CP511_CP510_ASSETS_PASS: 846 original + 846 approved sheets; 1692 lanes")
if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--index",type=Path,required=True)
    p.add_argument("--library",type=Path,required=True)
    a=p.parse_args()
    verify(a.index,a.library)
