#!/usr/bin/env python3
"""Read-only structural audit of actual CP125 wfengine WF_TRACE output.
Does not identify donor moves, infer contacts, or rewrite any source data.
"""
import argparse
import json
import re
from pathlib import Path
FRAME_RE = re.compile(r'^tr f(\d+) o([0-3]) .*?\bst=([0-9A-Fa-f]+).*?\bfrm=([0-9A-Fa-f]+).*?\bhp2=(\d+)\b')
def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('trace',type=Path)
    ap.add_argument('--frames', type=int, default=120)
    ap.add_argument('--out',type=Path)
    args=ap.parse_args()
    observed={}
    for line in args.trace.read_text(errors='replace').splitlines():
        m=FRAME_RE.match(line)
        if m:
            f,slot,state,anim,hp=m.groups()
            k=int(f);s=int(slot)
            if s in observed.setdefault(k,{}):
                raise ValueError(f'duplicate native observation at step {k}, slot {s}')
            observed[k][s]={'state':int(state,16),'frame':int(anim,16),'health_display':int(hp)}
    if sorted(observed)!=list(range(args.frames)):
        raise ValueError(f'non-contiguous native timeline: got {len(observed)}, expected {args.frames}')
    if any(sorted(slots)!=[0,1,2,3] for slots in observed.values()):
        raise ValueError('missing or duplicated native actor observations')
    transitions=sum(observed[f][s]['state']!=observed[f-1][s]['state'] for f in range(1,args.frames) for s in range(4))
    anim_changes=sum(observed[f][s]['frame']!=observed[f-1][s]['frame'] for f in range(1,args.frames) for s in range(4))
    result={'real_native_engine_frames':args.frames,'recorded_wrestler_snapshots':len(observed)*4,'native_state_changes':transitions,'native_animation_frame_changes':anim_changes,'contiguous_slots':True,'donor_contact_certified':False,'native_engine_mutated':False}
    if args.out:
        args.out.write_text(json.dumps(result,indent=2)+'\n')
    print('CP494 REAL-NATIVE-TRACE PASS',json.dumps(result))
if __name__=='__main__':main()
