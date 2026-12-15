#!/usr/bin/env python3
"""CP501 source-metadata foreground/overlay matching. No runtime/gameplay inference.

Only accepts exact source-name suffix aliases (Foreground/FG/Fore) and
an exactly matched source actor group. Neither actor-v-actor move pairing
nor authored frame time/visibility is inferred from these names.
"""
from __future__ import annotations
import argparse
from collections import Counter, defaultdict
import csv
import hashlib
import json
from pathlib import Path

SUFFIXES = ('Foreground', 'FG', 'Fore')
SOURCE_FILES = {
    'sequence': 'retro_move_factory_source_sequences.csv',
    'sprite': 'CP481_source_sprite_definitions.csv',
    'frame': 'CP481_source_frame_crosswalk.csv',
    'speed': 'CP488_all_18893_original_sprite_speeds.csv',
}

def read_table(path: Path):
    with path.open(encoding='utf-8-sig', newline='') as handle:
        return list(csv.DictReader(handle))

def write_table(path: Path, fields: list[str], rows: list[dict]):
    with path.open('w', encoding='utf-8', newline='') as handle:
        writer = csv.DictWriter(handle, fieldnames=fields, lineterminator='\n', extrasaction='ignore')
        writer.writeheader()
        writer.writerows(rows)

def recover(inputs: Path, outputs: Path):
    outputs.mkdir(parents=True, exist_ok=True)
    data = {name: read_table(inputs / file) for name, file in SOURCE_FILES.items()}
    seq = data['sequence']; sprites = data['sprite']; frame_rows = data['frame']; speed_rows = data['speed']
    # Assert all joined donor identities, not just candidate subset.
    spr = {int(row['sprite_id']): row for row in sprites}
    speeds = {int(row['sprite_id']): row for row in speed_rows}
    assert len(spr) == len(sprites) == 18893
    assert len(seq) == 15944
    assert len(speeds) == len(speed_rows) == 18893
    groups = {(row['original_actor_group'], row['source_sprite_name']): row for row in seq}
    assert len(groups) == len(seq)
    ordinal_frames = defaultdict(dict)
    for f in frame_rows:
        sid = int(f['sprite_id']); ordinal = int(f['ordinal'])
        assert ordinal >= 0 and ordinal not in ordinal_frames[sid]
        ordinal_frames[sid][ordinal] = f
    assert len(frame_rows) == sum(len(v) for v in ordinal_frames.values())
    for row in seq:
        sid = int(row['source_sprite_id'])
        assert row['source_sprite_name'] == spr[sid]['sprite_name'] == speeds[sid]['sprite_name']
        assert int(row['source_frames']) == int(spr[sid]['frame_count']) == int(speeds[sid]['source_frames'])
        assert set(ordinal_frames[sid]) == set(range(int(row['source_frames'])))
    assert len(ordinal_frames) == len(sprites)

    pair_rows = []; unmatched_rows = []; aligned_frames = []; machine_rows = []
    for overlay in seq:
        name = overlay['source_sprite_name']
        suffix = next((s for s in SUFFIXES if name.endswith(s)), None)
        if suffix is None: continue
        base_name = name[:-len(suffix)]
        base = groups.get((overlay['original_actor_group'], base_name))
        if base is None:
            unmatched_rows.append(dict(actor_group=overlay['original_actor_group'], overlay_sprite_id=overlay['source_sprite_id'], overlay_name=name, suffix=suffix, proposed_base_name=base_name, status='no_exact_same_group_base'))
            continue
        base_id = int(base['source_sprite_id']); overlay_id = int(overlay['source_sprite_id'])
        base_frames = int(base['source_frames']); over_frames = int(overlay['source_frames'])
        speed_b, speed_o = speeds[base_id], speeds[overlay_id]
        speed_equal = (speed_b['source_sprite_speed'] == speed_o['source_sprite_speed'] and speed_b['source_sprite_speed_type'] == speed_o['source_sprite_speed_type'])
        frame_equal = base_frames == over_frames
        # Canvas is a source-declared sprite canvas and is NOT a measured image similarity.
        canvas_equal = spr[base_id]['canvas_w'] == spr[overlay_id]['canvas_w'] and spr[base_id]['canvas_h'] == spr[overlay_id]['canvas_h']
        status = 'same_frame_count' if frame_equal else 'different_frame_count'
        pair_index = len(pair_rows)
        row = dict(pair_index=pair_index, actor_group=overlay['original_actor_group'], base_sprite_id=base_id,
                   base_name=base_name, overlay_sprite_id=overlay_id, overlay_name=name, overlay_suffix=suffix,
                   base_frames=base_frames, overlay_frames=over_frames, frame_count_alignment=status,
                   canvas_equal=str(canvas_equal).lower(), declared_speed_equal=str(speed_equal).lower(),
                   base_speed=speed_b['source_sprite_speed'], overlay_speed=speed_o['source_sprite_speed'],
                   base_speed_type=speed_b['source_sprite_speed_type'], overlay_speed_type=speed_o['source_sprite_speed_type'],
                   base_canvas_w=spr[base_id]['canvas_w'], base_canvas_h=spr[base_id]['canvas_h'],
                   overlay_canvas_w=spr[overlay_id]['canvas_w'], overlay_canvas_h=spr[overlay_id]['canvas_h'],
                   original_runtime_visibility_verified='false', original_effective_frame_timing_verified='false',
                   attacker_recipient_pairing_verified='false', source_evidence='exact_same_actor_group_source_name_suffix')
        pair_rows.append(row)
        machine_rows.append(dict(pair_index=pair_index, base_id=base_id, overlay_id=overlay_id,
                                 base_frames=base_frames, overlay_frames=over_frames,
                                 base_speed_type=int(speed_b['source_sprite_speed_type']),
                                 overlay_speed_type=int(speed_o['source_sprite_speed_type']),
                                 aligned=int(frame_equal), declared_speed_equal=int(speed_equal)))
        if frame_equal:
            for ordinal in range(base_frames):
                b = ordinal_frames[base_id][ordinal]; o = ordinal_frames[overlay_id][ordinal]
                aligned_frames.append(dict(pair_index=pair_index, ordinal=ordinal, base_sprite_id=base_id, overlay_sprite_id=overlay_id,
                    base_texture_id=b['texture_id'], base_source_x=b['source_x'], base_source_y=b['source_y'],
                    base_source_w=b['source_w'], base_source_h=b['source_h'], base_offset_x=b['offset_x'], base_offset_y=b['offset_y'],
                    overlay_texture_id=o['texture_id'], overlay_source_x=o['source_x'], overlay_source_y=o['source_y'],
                    overlay_source_w=o['source_w'], overlay_source_h=o['source_h'], overlay_offset_x=o['offset_x'], overlay_offset_y=o['offset_y'],
                    inferred_effective_frame_time=''))

    assert all(int(r['overlay_sprite_id']) != int(r['base_sprite_id']) for r in pair_rows)
    assert len({int(r['overlay_sprite_id']) for r in pair_rows}) == len(pair_rows)
    assert len({int(r['overlay_sprite_id']) for r in unmatched_rows}) == len(unmatched_rows)
    assert len(pair_rows) + len(unmatched_rows) == sum(any(r['source_sprite_name'].endswith(s) for s in SUFFIXES) for r in seq)
    write_table(outputs/'overlay_pair_candidates.csv', list(pair_rows[0]), pair_rows)
    write_table(outputs/'overlay_without_exact_base.csv', list(unmatched_rows[0]), unmatched_rows)
    write_table(outputs/'aligned_source_frame_geometry.csv', list(aligned_frames[0]), aligned_frames)
    write_table(outputs/'pairs_machine.csv', list(machine_rows[0]), machine_rows)
    # TSV with only numeric columns enables independent small C parser, Ghidra inspection.
    columns=list(machine_rows[0])
    (outputs/'pairs_native.tsv').write_text('\n'.join('\t'.join(str(r[k]) for k in columns) for r in machine_rows)+'\n',encoding='ascii')
    by_group = Counter(r['actor_group'] for r in pair_rows)
    mismatch = [r for r in pair_rows if r['frame_count_alignment'] == 'different_frame_count']
    report = {
        'schema': 'SWF_CP501_SOURCE_OVERLAY_INDEX_V1',
        'donor_policy': 'exact-name same-actor source overlay references only; no gameplay-loop or actor-v-actor move claims',
        'source_sha256': {k: hashlib.sha256((inputs/v).read_bytes()).hexdigest() for k,v in SOURCE_FILES.items()},
        'source_sequence_count': len(seq), 'source_frame_rows': len(frame_rows),
        'candidate_overlay_pairs': len(pair_rows), 'unmatched_suffix_overlays': len(unmatched_rows),
        'frame_count_equal': len(pair_rows)-len(mismatch), 'frame_count_different': len(mismatch),
        'frame_ordinal_crosswalk_rows': len(aligned_frames),
        'declared_speed_agreements': sum(r['declared_speed_equal']=='true' for r in pair_rows),
        'declared_canvas_agreements': sum(r['canvas_equal']=='true' for r in pair_rows),
        'actor_groups_with_pairs': len(by_group), 'pairs_by_actor_group': dict(sorted(by_group.items())),
        'proof_limit': 'No original effective timing, pairing of two performers, visual acceptance or native move use verified',
    }
    (outputs/'recovery_summary.json').write_text(json.dumps(report,indent=2,sort_keys=True)+'\n')
    print(json.dumps(report,indent=2))
    return report

if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('inputs',type=Path);ap.add_argument('outputs',type=Path)
    args=ap.parse_args();recover(args.inputs,args.outputs)
