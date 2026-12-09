#!/usr/bin/env python3
"""Fail-closed gate: a single donor cannot silently satisfy multiple targets.

Usage: python tools/sprite_factory_collision_gate.py LEDGER.json
Exit 1 if source-image hash collisions exist, 0 if each checked target has
independent source imagery, and 2 if the input cannot be checked.
"""
import collections
import json
import sys
from pathlib import Path


def collisions(rows):
    groups = collections.defaultdict(set)
    for row in rows:
        if row.get('status') not in ('staged_not_accepted', 'accepted', 'needs_anatomical_review'):
            continue
        key = row.get('key')
        digest = row.get('source_sha256')
        if not isinstance(key, str) or not isinstance(digest, str) or not digest:
            raise ValueError('missing key or source_sha256')
        groups[digest].add(key)
    return {digest: sorted(keys) for digest, keys in groups.items() if len(keys) > 1}


def main(path):
    try:
        rows = json.loads(Path(path).read_text())
        if not isinstance(rows, list):
            raise ValueError('ledger must be an array')
        found = collisions(rows)
    except (OSError, ValueError, TypeError, json.JSONDecodeError) as exc:
        print(json.dumps({'status': 'invalid_ledger', 'error': str(exc)}))
        return 2
    print(json.dumps({'status': 'blocked' if found else 'clear',
                      'collision_groups': len(found),
                      'affected_targets': len(set().union(*found.values())) if found else 0,
                      'collisions': found}, indent=2))
    return 1 if found else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1]) if len(sys.argv) == 2 else 2)
