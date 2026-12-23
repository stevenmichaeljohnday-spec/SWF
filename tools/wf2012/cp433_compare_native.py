#!/usr/bin/env python3
"""CP433: compare REAL native match traces and final frames, never fabricate a match.

Input files must be captured independently by the native engine. A matching
SHA proves parity of captured bytes, not original donor 2012 art integration.
"""
from __future__ import annotations
import argparse
import hashlib
import json
import re
from pathlib import Path

HEADER = re.compile(r'^SWF_NATIVE_PAIR_CONCURRENT frame=(\d+) count=(\d+)')
PART = re.compile(r' pair(\d+)=(\d+)/(\d+):0x([0-9a-fA-F]{1,2}):(\d+)/(\d+)')
TRACE = re.compile(r'^tr f\d+ ')

class EvidenceError(ValueError):
    pass

def digest(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()

def validate(baseline_log: Path, instrumented_log: Path,
             baseline_frame: Path, instrumented_frame: Path,
             expected_trace_lines: int = 0, min_concurrent_frames: int = 1) -> dict:
    for path in (baseline_log, instrumented_log, baseline_frame, instrumented_frame):
        if not path.is_file() or path.is_symlink():
            raise EvidenceError('required native evidence is missing or symlinked')
    a = baseline_log.read_text().splitlines()
    b = instrumented_log.read_text().splitlines()
    trace_a = [line for line in a if TRACE.match(line)]
    trace_b = [line for line in b if TRACE.match(line)]
    if not trace_a or trace_a != trace_b:
        raise EvidenceError('native match-state trace diverged')
    if expected_trace_lines and len(trace_a) != expected_trace_lines:
        raise EvidenceError('wrong number of native match-state trace lines')
    before = baseline_frame.read_bytes()
    after = instrumented_frame.read_bytes()
    if not before.startswith(b'P6\n') or not after.startswith(b'P6\n'):
        raise EvidenceError('native screenshots must be raw P6 PPM')
    if before != after:
        raise EvidenceError('native screenshots changed after instrumentation')
    probes = [line for line in b if line.startswith('SWF_NATIVE_PAIR_CONCURRENT')]
    if len(probes) < min_concurrent_frames:
        raise EvidenceError('insufficient real concurrent native move evidence')
    last_frame = -1
    maximum = 0
    first_frame = None
    for line in probes:
        match = HEADER.match(line)
        if not match:
            raise EvidenceError('malformed native concurrent-pair event')
        frame, count = (int(x) for x in match.groups())
        if frame <= last_frame or count < 2 or count > 6:
            raise EvidenceError('invalid native pair event time/count')
        last_frame = frame
        if first_frame is None:
            first_frame = frame
        found = PART.findall(line)
        if len(found) != count or [int(p[0]) for p in found] != list(range(count)):
            raise EvidenceError('native pair event record incomplete')
        persons: set[int] = set()
        for _, attacker, victim, _, _, _ in found:
            aa, vv = int(attacker), int(victim)
            if aa == vv or aa < 0 or vv < 0 or aa >= 12 or vv >= 12 or aa in persons or vv in persons:
                raise EvidenceError('native event assigns overlapping paired actors')
            persons.update((aa,vv))
        maximum = max(maximum,count)
    return {
        'schema': 'swf.cp433.real-native-pair-evidence.v1',
        'status': 'REAL_NATIVE_ENGINE_TRACE_PARITY',
        'baseline_trace_lines': len(trace_a),
        'instrumented_trace_lines': len(trace_b),
        'native_state_traces_identical': True,
        'native_final_frame_byte_identical': True,
        'real_native_concurrent_pair_frames': len(probes),
        'first_concurrent_frame': first_frame,
        'maximum_simultaneous_disjoint_native_pairs': maximum,
        'original_2012_art_in_native_match_verified': False,
        'genuine_four_player_donor_animation_verified': False,
        'native_engine_mechanics_changed': False,
        'baseline_log_sha256': digest(baseline_log),
        'instrumented_log_sha256': digest(instrumented_log),
        'final_frame_sha256': digest(baseline_frame),
    }

def main() -> None:
    a=argparse.ArgumentParser(description=__doc__)
    a.add_argument('--baseline-log',type=Path,required=True)
    a.add_argument('--instrumented-log',type=Path,required=True)
    a.add_argument('--baseline-frame',type=Path,required=True)
    a.add_argument('--instrumented-frame',type=Path,required=True)
    a.add_argument('--expected-trace-lines',type=int,default=0)
    a.add_argument('--min-concurrent-frames',type=int,default=1)
    a.add_argument('--out',type=Path)
    args=a.parse_args()
    evidence = validate(args.baseline_log,args.instrumented_log,
                        args.baseline_frame,args.instrumented_frame,
                        args.expected_trace_lines,args.min_concurrent_frames)
    if args.out:
        if args.out.exists(): raise EvidenceError('refusing to overwrite existing native evidence')
        args.out.parent.mkdir(parents=True,exist_ok=True)
        args.out.write_text(json.dumps(evidence,indent=2)+'\n')
    print(json.dumps(evidence,indent=2))
if __name__=='__main__':main()
