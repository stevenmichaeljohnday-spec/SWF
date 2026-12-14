#!/usr/bin/env python3
"""CP430: hash-bound source RAM packet review queue, NEVER wrestler certification.

Inputs: CP429 capture-audit JSON and native C packet sequence CSV. Only genuine
source capture runs may be used for artwork analysis. Tests generate synthetic
formats solely to exercise verification logic.
"""
from __future__ import annotations
import argparse
import csv
import hashlib
import json
from collections import defaultdict
from pathlib import Path
from typing import Any

EXPECTED_COLUMNS = ('frame', 'packet', 'track_id', 'tile', 'bank', 'chain',
                    'x', 'y', 'age', 'ambiguous', 'candidates', 'owner_verified')
SOURCE_SIZES = {'sprite': 1024, 'palette': 768}
MAX_SPRITES = 102
ROSTER = ('Hulk Hogan', 'Randy Savage', 'Ultimate Warrior', 'Big Boss Man',
          'Hacksaw Jim Duggan', 'Honky Tonk Man', 'Ted DiBiase', 'Andre the Giant')

class ReviewEvidenceError(ValueError):
    pass

def _require(condition: bool, message: str) -> None:
    if not condition:
        raise ReviewEvidenceError(message)

def _object(path: Path) -> dict[str, Any]:
    data = json.loads(path.read_text())
    _require(isinstance(data, dict), f'invalid JSON object: {path.name}')
    return data

def _safe_file(root: Path, relative: str) -> Path:
    _require(isinstance(relative, str) and relative and '/' not in relative and
             '\\' not in relative and relative not in ('.', '..'),
             'capture manifest filename must be a basename')
    path = root / relative
    _require(path.is_file() and not path.is_symlink(), 'missing or symlinked source asset')
    return path

def validate_source(audit: dict[str, Any], capture_root: Path) -> list[int]:
    _require(audit.get('schema') == 'swf.wf89.cp429.capture-audit.v1', 'unknown source audit schema')
    period = audit.get('frame_period')
    _require(type(period) is int and 1 <= period <= 10000, 'invalid frame period')
    entries = audit.get('frames')
    _require(isinstance(entries, list) and 1 <= len(entries) <= 20000,
             'capture frame manifest is empty/oversized')
    _require(audit.get('frame_count') == len(entries), 'incorrect source frame count')
    frames: list[int] = []
    for entry in entries:
        _require(isinstance(entry, dict), 'invalid capture frame record')
        f = entry.get('frame')
        _require(type(f) is int and 0 <= f <= 999999999999, 'invalid capture frame index')
        frames.append(f)
        assets = entry.get('assets')
        _require(isinstance(assets, dict) and set(assets) == set(SOURCE_SIZES),
                 'source sprite/palette pair missing')
        for kind, expected_size in SOURCE_SIZES.items():
            item = assets[kind]
            _require(isinstance(item, dict) and item.get('bytes') == expected_size,
                     'invalid declared source size')
            expected_filename = f'frame_{f:06d}_{kind}.bin'
            _require(item.get('filename') == expected_filename, 'frame filename mismatch')
            file = _safe_file(capture_root, expected_filename)
            content = file.read_bytes()
            _require(len(content) == expected_size, 'captured source RAM size changed')
            _require(hashlib.sha256(content).hexdigest() == item.get('sha256'),
                     'captured source RAM hash changed')
        _require(entry.get('native_playability_verified') is False,
                 'capture audit cannot declare native playable evidence')
    _require(frames == list(range(frames[0], frames[-1] + 1, period)),
             'capture is not consecutive at declared interval')
    _require(audit.get('first_frame') == frames[0] and
             audit.get('last_frame') == frames[-1], 'capture bounds mismatch')
    _require(audit.get('wrestler_ownership_verified') == 0 and
             audit.get('native_mixed_source_gameplay_verified') is False,
             'source audit contains invalid ownership/gameplay claim')
    return frames

def validate_roster(roster: dict[str, Any]) -> None:
    actors = roster.get('actors')
    _require(isinstance(actors, list) and len(actors) == 8, 'incomplete eight-wrestler manifest')
    names = [a.get('name') for a in actors if isinstance(a, dict)]
    _require(set(names) == set(ROSTER) and len(set(names)) == 8,
             'unexpected or duplicated source wrestler')
    _require(roster.get('native_status') == 'NOT_INTEGRATED',
             'this source queue cannot certify native integration')
    for a in actors:
        _require(a.get('source_composition_verified') is False and
                 a.get('palette_verified') is False and
                 a.get('native_geometry_verified') is False,
                 'review queue cannot accept already-certified artwork manifest')
    andre = next(a for a in actors if a['name'] == 'Andre the Giant')
    _require(andre.get('body_class') == 'giant', 'Andre giant identity must be preserved')

def decode_enabled_source_packets(root: Path, frame: int) -> dict[int, dict[str, int]]:
    """Independently check native CSV against the real CP426 5-word RAM format."""
    data = _safe_file(root, f'frame_{frame:06d}_sprite.bin').read_bytes()
    _require(len(data) == SOURCE_SIZES['sprite'], 'source sprite RAM changed during review')
    words = [int.from_bytes(data[j:j+2], 'big') for j in range(0, 1024, 2)]
    decoded = {}
    for index in range(MAX_SPRITES):
        offset = 5 * index
        w0, w1, w2, w3, w4 = words[offset:offset+5]
        if not (w1 & 1):
            continue
        yy = (w0 & 255) | ((w1 & 4) << 6)
        xx = (w4 & 255) | ((w1 & 8) << 5)
        chain = 1 + ((w1 >> 1) & 1)
        tile = ((w3 & 255) | ((w2 & 63) << 8)) & ~(chain - 1)
        decoded[index] = {'tile': tile, 'bank': (w1 >> 4) & 15,
                          'chain': chain, 'x': ((256 - xx) & 511) - 16,
                          'y': ((256 - yy) & 511) - 16}
    return decoded

def validate_packets(csv_path: Path, frames: list[int],
                     capture_root: Path) -> list[dict[str, int]]:
    _require(csv_path.is_file() and not csv_path.is_symlink(), 'packet CSV missing')
    with csv_path.open(newline='') as stream:
        reader = csv.DictReader(stream, strict=True)
        _require(tuple(reader.fieldnames or ()) == EXPECTED_COLUMNS,
                 'source packet CSV columns do not match native diagnostic')
        parsed = []
        for raw in reader:
            _require(None not in raw and None not in raw.values(), 'malformed packet CSV row')
            try:
                row = {k: int(raw[k]) for k in EXPECTED_COLUMNS}
            except (ValueError, TypeError) as e:
                raise ReviewEvidenceError('noninteger native packet observation') from e
            parsed.append(row)
    valid_frames = set(frames)
    unique_pairs: set[tuple[int, int]] = set()
    previous_frame = -1
    ids_in_frame: dict[int, set[int]] = defaultdict(set)
    tracks: dict[int, list[dict[str, int]]] = defaultdict(list)
    _require(len(parsed) <= len(frames) * MAX_SPRITES, 'packet CSV exceeds frame capacity')
    for row in parsed:
        f, packet, tid = row['frame'], row['packet'], row['track_id']
        _require(f in valid_frames and f >= previous_frame, 'unsorted or out-of-range source frame')
        previous_frame = f
        _require(0 <= packet < MAX_SPRITES and (f, packet) not in unique_pairs,
                 'invalid or duplicate source packet index')
        unique_pairs.add((f, packet))
        _require(1 <= tid <= 4294967294 and tid not in ids_in_frame[f],
                 'invalid/reused source track ID within frame')
        ids_in_frame[f].add(tid)
        _require(0 <= row['tile'] < 16384 and 0 <= row['bank'] <= 15 and
                 1 <= row['chain'] <= 2 and -512 <= row['x'] <= 512 and
                 -512 <= row['y'] <= 512, 'invalid source packet geometry/bank')
        _require(1 <= row['age'] <= 65535 and 0 <= row['candidates'] <= MAX_SPRITES,
                 'invalid source tracking continuity fields')
        _require(row['ambiguous'] in (0, 1) and row['owner_verified'] == 0,
                 'unreviewed capture cannot declare ownership')
        _require(not row['ambiguous'] or row['age'] == 1,
                 'ambiguous source packet cannot continue previous track')
        tracks[tid].append(row)
    per_frame = defaultdict(dict)
    for row in parsed:
        per_frame[row['frame']][row['packet']] = row
    for frame in frames:
        source = decode_enabled_source_packets(capture_root, frame)
        found = per_frame[frame]
        _require(set(source) == set(found), 'native packet CSV omits/adds source packet')
        for packet_index, expected in source.items():
            row = found[packet_index]
            _require(all(row[k] == v for k, v in expected.items()),
                     'native packet CSV does not match captured sprite RAM')
    position = {f: i for i, f in enumerate(frames)}
    for tid, observations in tracks.items():
        for i, row in enumerate(observations):
            _require(row['age'] == min(i + 1, 65535),
                     f'inconsistent native age for track {tid}')
            if i:
                _require(position[row['frame']] == position[observations[i - 1]['frame']] + 1,
                         'track ID reappeared after a missing frame')
                _require(abs(row['x'] - observations[i-1]['x']) +
                         abs(row['y'] - observations[i-1]['y']) <= 32,
                         'native track exceeds displacement contract')
                _require(row['tile'] == observations[i-1]['tile'] and
                         row['bank'] == observations[i-1]['bank'] and
                         row['chain'] == observations[i-1]['chain'],
                         'track identity changed source tile/bank/chain')
    return parsed

def build_queue(capture_root: Path, audit_file: Path, csv_file: Path,
                roster_file: Path) -> dict[str, Any]:
    audit = _object(audit_file)
    roster = _object(roster_file)
    frames = validate_source(audit, capture_root)
    validate_roster(roster)
    packets = validate_packets(csv_file, frames, capture_root)
    tracks = defaultdict(list)
    for item in packets:
        tracks[item['track_id']].append(item)
    candidates = []
    for tid, track in sorted(tracks.items()):
        candidates.append({
            'source_track_id': tid,
            'first_frame': track[0]['frame'],
            'last_frame': track[-1]['frame'],
            'observed_frames': len(track),
            'contains_ambiguous_packet': any(p['ambiguous'] for p in track),
            'frame_packet_refs': [{'frame': p['frame'], 'packet': p['packet'],
                                   'tile': p['tile'], 'bank': p['bank'],
                                   'x': p['x'], 'y': p['y']} for p in track],
            'review_status': 'PENDING_SOURCE_WRESTLER_ATTRIBUTION',
            'wrestler_identity': None,
            'approved_pose': False,
        })
    return {
        'schema': 'swf.wf89.cp430.review-queue.v1',
        'source_audit_sha256': hashlib.sha256(audit_file.read_bytes()).hexdigest(),
        'native_packet_csv_sha256': hashlib.sha256(csv_file.read_bytes()).hexdigest(),
        'source_roster_sha256': hashlib.sha256(roster_file.read_bytes()).hexdigest(),
        'source_frame_count': len(frames),
        'source_packet_observations': len(packets),
        'provisional_tracks': len(candidates),
        'source_wrestler_ownership_verified': 0,
        'native_wrestlers_certified': 0,
        'genuine_gameplay_renders_verified': 0,
        'source_genuine_provenance_authenticated': False,
        'review_required': ['actor source-frame screenshots', 'packet-to-wrestler ownership',
                            'assembled animation and timing', 'palette and geometry',
                            'authentic SELECT/HUD portraits', 'native match footage'],
        'roster': [{'name': name, 'attributed_source_tracks': [],
                    'source_poses_approved': 0, 'native_ready': False}
                   for name in ROSTER],
        'tracks': candidates,
    }

def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--capture-root', type=Path, required=True)
    ap.add_argument('--capture-audit', type=Path, required=True)
    ap.add_argument('--native-packets', type=Path, required=True)
    ap.add_argument('--roster', type=Path, required=True)
    ap.add_argument('--out', type=Path, required=True)
    args = ap.parse_args()
    if args.out.exists():
        raise ReviewEvidenceError('refusing to overwrite an existing review queue')
    report = build_queue(args.capture_root, args.capture_audit,
                         args.native_packets, args.roster)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({k: v for k, v in report.items() if k not in ('roster', 'tracks')}, indent=2))

if __name__ == '__main__':
    main()
