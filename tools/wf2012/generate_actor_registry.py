#!/usr/bin/env python3
"""Reproduce private native slot-to-2012 source-group index from CP412/CP413 manifests.

Only the generator is public; the resulting C registry and donor data are private.
"""
import argparse
import json
from pathlib import Path

def build(report_path: Path, staging_path: Path, output: Path):
    chars=json.loads(report_path.read_text())["characters"]
    actors=json.loads(staging_path.read_text())["actors"]
    if len(chars)!=38 or len(actors)!=38:
        raise ValueError("expected exactly 38 recovered 2012 characters")
    by_name={c["source_character"]:i for i,c in enumerate(chars)}
    if len(by_name)!=38: raise ValueError("duplicate source character")
    names=[a["source_character"] for a in actors]
    slots=[int(a["proposed_slot"]) for a in actors]
    if len(set(names))!=38 or set(names)!=set(by_name):
        raise ValueError("source/staging registry does not match exactly")
    if len(set(slots))!=38 or set(slots)!=set(range(44,76))|set(range(33,39)):
        raise ValueError("native reserved 38-slot layout changed")
    lines=['#include "actor_moves.h"',
           'extern const wf_move_group wf_2012_roster_groups[38][9];',
           'const actor_moves roster[38]={']
    for a in actors:
        slot=int(a["proposed_slot"])
        idx=by_name[a["source_character"]]
        lines.append(f'{{{slot},wf_2012_roster_groups[{idx}],9}},')
    lines.extend(['};',''])
    output.parent.mkdir(parents=True,exist_ok=True)
    output.write_text("\n".join(lines))
    return {"characters":38,"source_groups":342,"slots":slots}

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--report",required=True,type=Path)
    p.add_argument("--staging",required=True,type=Path)
    p.add_argument("--out",required=True,type=Path)
    a=p.parse_args()
    print(build(a.report,a.staging,a.out))
