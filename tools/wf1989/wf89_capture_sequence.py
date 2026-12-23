#!/usr/bin/env python3
"""CP429: audit Superstars consecutive source RAM captures without gameplay claims."""
from __future__ import annotations
import argparse
import hashlib
import json
import re
from pathlib import Path

PATTERN = re.compile(r'^frame_(\d{6,12})_(sprite|palette)\.bin$')
SIZES = {'sprite': 0x400, 'palette': 0x300}

def audit(directory: Path, first: int | None = None, last: int | None = None,
          period: int = 1) -> dict:
    if period < 1 or period > 10000:
        raise ValueError('invalid capture period')
    if not directory.is_dir():
        raise ValueError('capture directory missing')
    captures: dict[int, dict[str, Path]] = {}
    for path in directory.iterdir():
        match = PATTERN.fullmatch(path.name)
        if not match:
            if path.name.startswith('frame_') and path.suffix == '.bin':
                raise ValueError(f'unrecognised source capture: {path.name}')
            continue
        frame = int(match.group(1))
        kind = match.group(2)
        if not path.is_file() or path.is_symlink():
            raise ValueError('invalid capture file')
        if kind in captures.setdefault(frame, {}):
            raise ValueError('duplicate capture')
        captures[frame][kind] = path
    if not captures:
        raise ValueError('no original source snapshots found')
    frames = sorted(captures)
    start = frames[0] if first is None else first
    stop = frames[-1] if last is None else last
    if start < 0 or stop < start or start % period != stop % period:
        raise ValueError('invalid frame interval')
    expected = list(range(start, stop + 1, period))
    if frames != expected:
        raise ValueError('source sequence has missing/extra/irregular frames')
    result = []
    for frame in frames:
        pair = captures[frame]
        if set(pair) != set(SIZES):
            raise ValueError(f'incomplete sprite/palette pair at {frame}')
        asset = {}
        for kind in ('sprite', 'palette'):
            path = pair[kind]
            data = path.read_bytes()
            if len(data) != SIZES[kind]:
                raise ValueError(f'{kind} RAM size mismatch at {frame}')
            asset[kind] = {'filename': path.name, 'bytes': len(data),
                           'sha256': hashlib.sha256(data).hexdigest()}
        result.append({'frame': frame, 'assets': asset,
                       'source_wrestler_identity': None,
                       'source_animation_phase': None,
                       'native_playability_verified': False})
    return {'schema': 'swf.wf89.cp429.capture-audit.v1',
            'frame_period': period, 'first_frame': start, 'last_frame': stop,
            'frame_count': len(result), 'frames': result,
            'wrestler_ownership_verified': 0,
            'native_mixed_source_gameplay_verified': False,
            'review_status': 'source RAM captured; wrestler attribution pending'}

def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument('directory', type=Path)
    ap.add_argument('--period', type=int, default=1)
    ap.add_argument('--first', type=int)
    ap.add_argument('--last', type=int)
    ap.add_argument('--out', type=Path)
    args = ap.parse_args()
    report = audit(args.directory, args.first, args.last, args.period)
    if args.out:
        if args.out.exists():
            raise ValueError('refusing to overwrite existing audit')
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({k: v for k, v in report.items() if k != 'frames'}, indent=2))

if __name__ == '__main__':
    main()
