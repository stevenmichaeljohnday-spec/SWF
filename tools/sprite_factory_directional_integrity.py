#!/usr/bin/env python3
"""Fail-closed validation of independent wrestler pose extensions.

Verifies new poses, record-by-record mirror symmetry, and preservation of every
baseline pose. Does not mutate packages or perform anatomical approval.
"""
import argparse
import json
import sys
from pathlib import Path

RECORD_KEYS = ('tile', 'x', 'y', 'flipx', 'flipy', 'chain', 'pal')


def load(path):
    data = json.loads(path.read_text())
    if not isinstance(data, dict):
        raise ValueError(f'{path}: expected JSON object')
    return data


def check(source: Path, candidate: Path, new_poses):
    before = load(source / 'poses.json')
    after = load(candidate / 'poses.json')
    tile_ids = set(load(candidate / 'tiles.json')['tiles'])
    errors = []
    new = {str(p) for p in new_poses}
    if not new or not all(str(p).isdecimal() and 0 <= int(p) < 1024 for p in new):
        return ['invalid or empty requested pose set']
    if before.keys() != after.keys():
        return ['pose family keys changed']
    for family in before:
        a, b = before[family], after[family]
        if not isinstance(a, dict) or not isinstance(b, dict):
            errors.append(f'{family}: invalid pose family')
            continue
        existing_changes = set(a) - set(b) | {key for key in set(a) & set(b) if a[key] != b[key]}
        if existing_changes:
            errors.append(f'{family}: existing poses changed or removed: {sorted(existing_changes)[:8]}')
        additions = set(b) - set(a)
        expected = new if family == 'poses' else set()
        if additions != expected:
            errors.append(f'{family}: new pose keys {sorted(additions)}, expected {sorted(expected)}')
    for pose in sorted(new):
        entry = after.get('poses', {}).get(pose, {})
        own = entry.get('own')
        mirrored = entry.get('own_f')
        if not isinstance(own, list) or not own or not isinstance(mirrored, list) or len(own) != len(mirrored):
            errors.append(f'{pose}: empty or unequal directional record lists')
            continue
        for index, (record, flipped) in enumerate(zip(own, mirrored)):
            if not isinstance(record, dict) or not isinstance(flipped, dict) or any(k not in record or k not in flipped for k in RECORD_KEYS):
                errors.append(f'{pose} record {index}: missing fields')
                continue
            if any(type(record[k]) is not int or type(flipped[k]) is not int for k in RECORD_KEYS):
                errors.append(f'{pose} record {index}: non-integer field')
                continue
            if record['tile'] not in tile_ids:
                errors.append(f'{pose} record {index}: tile not in packed tile inventory')
            if record['flipx'] not in (0, 1) or flipped['flipx'] not in (0, 1):
                errors.append(f'{pose} record {index}: invalid x-flip bit')
            if record['flipy'] not in (0, 1) or flipped['flipy'] not in (0, 1):
                errors.append(f'{pose} record {index}: invalid y-flip bit')
            for k in ('tile', 'y', 'flipy', 'chain', 'pal'):
                if record[k] != flipped[k]:
                    errors.append(f'{pose} record {index}: mismatched {k}')
            if flipped['x'] != -record['x'] or flipped['flipx'] != 1 - record['flipx']:
                errors.append(f'{pose} record {index}: invalid mirror coordinates/flip')
    return errors


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--candidate', type=Path, required=True)
    parser.add_argument('--pose', type=int, action='append', required=True)
    args = parser.parse_args()
    try:
        errors = check(args.source, args.candidate, args.pose)
    except (ValueError, KeyError, OSError, TypeError) as exc:
        errors = [str(exc)]
    print(json.dumps({'status': 'passed' if not errors else 'blocked', 'pose_ids': args.pose, 'errors': errors}, indent=2))
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main())
