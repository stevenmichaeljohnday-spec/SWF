#!/usr/bin/env python3
"""Build a portable SWFRM01 source-art frame index from user-owned PNG contact sheets.
Does not modify pixels, infer frame timing or commit donor assets.
"""
import argparse
import csv
import hashlib
import json
import struct
import zipfile
from pathlib import Path
from PIL import Image
import io

REC = struct.Struct('<HIHHHHHHhhHH')
HEADER = struct.Struct('<8sII')
MAGIC = b'SWFRM01\0'

def build(src: Path, out: Path, verify_pixels: bool = True):
    out.mkdir(parents=True, exist_ok=True)
    records = []
    groups = []
    pages = {}
    per_actor = {}
    sprite_names = []
    seen = set()
    with zipfile.ZipFile(src) as archive:
        names = set(archive.namelist())
        badcrc = archive.testzip()
        if badcrc:
            raise ValueError(f'ZIP CRC failed: {badcrc}')
        actors = sorted({n.split('/')[0] for n in names if n.endswith('/animation_index.csv')})
        if len(actors) != 25:
            raise ValueError(f'Expected 25 indexed original wrestlers, got {len(actors)}')
        for actor_id, actor in enumerate(actors):
            groups.append({'id': actor_id, 'group': actor})
            data = archive.read(f'{actor}/animation_index.csv').decode('utf-8-sig').splitlines()
            reader = csv.DictReader(data)
            count = 0
            for row in reader:
                if row['group_name'] != actor:
                    raise ValueError(f'Mismatched actor {actor}: {row}')
                sprite_id = int(row['sprite_id'])
                ordinal = int(row['ordinal'])
                page = int(row['sheet_page'])
                sx = int(row['sheet_x']); sy = int(row['sheet_y'])
                w = int(row['source_w']); h = int(row['source_h'])
                ox = int(row['offset_x']); oy = int(row['offset_y'])
                cw = int(row['canvas_w']); ch = int(row['canvas_h'])
                if not (0 <= actor_id < 65536 and 0 <= sprite_id <= 0xffffffff and 0 <= ordinal <= 65535 and 0 <= page <= 65535 and
                        0 <= sx <= 65535 and 0 <= sy <= 65535 and 0 < w <= 65535 and 0 < h <= 65535 and
                        -32768 <= ox <= 32767 and -32768 <= oy <= 32767 and 0 < cw <= 65535 and 0 < ch <= 65535 and
                        0 <= ox and 0 <= oy and ox + w <= cw and oy + h <= ch):
                    raise ValueError(f'Invalid crop/canvas for {actor} id {sprite_id}/{ordinal}')
                key = (actor_id, sprite_id, ordinal)
                if key in seen:
                    raise ValueError(f'Duplicate frame: {key}')
                seen.add(key)
                filename = f'{actor}/sheet_{page:03}.png'
                if filename not in names:
                    raise ValueError(f'Missing image {filename}')
                records.append((actor_id, sprite_id, ordinal, page, sx, sy, w, h, ox, oy, cw, ch))
                sprite_names.append((actor_id, sprite_id, row['sprite_name']))
                count += 1
            per_actor[actor] = count
        for n in sorted(n for n in names if n.endswith('.png')):
            raw = archive.read(n)
            im = Image.open(io.BytesIO(raw))
            im.verify()
            im = Image.open(io.BytesIO(raw))
            if im.mode != 'RGBA':
                raise ValueError(f'Expected RGBA image: {n}')
            pages[n] = {'w': im.width, 'h': im.height, 'sha256': hashlib.sha256(raw).hexdigest()}
        for actor_id, sprite_id, ordinal, page, x, y, w, h, ox, oy, cw, ch in records:
            name = f'{actors[actor_id]}/sheet_{page:03}.png'
            img = pages[name]
            if x + w > img['w'] or y + h > img['h']:
                raise ValueError(f'Sheet crop out of bounds: {name} source sprite {sprite_id}/{ordinal}')
    records.sort(key=lambda r: (r[0], r[1], r[2]))
    with (out/'swfrm_frames.bin').open('wb') as fh:
        fh.write(HEADER.pack(MAGIC, len(records), len(groups)))
        for rec in records: fh.write(REC.pack(*rec))
    (out/'swfrm_groups.json').write_text(json.dumps(groups, indent=2)+'\n')
    (out/'swfrm_sheet_integrity.json').write_text(json.dumps(pages, indent=2)+'\n')
    (out/'swfrm_sprite_names.csv').write_text('actor_id,sprite_id,sprite_name\n'+''.join(f'{a},{s},{n}\n' for a,s,n in sorted(set(sprite_names))))
    report = {'source_zip': src.name, 'source_zip_sha256': hashlib.file_digest(src.open('rb'), 'sha256').hexdigest(),
              'record_bytes': REC.size, 'frame_count': len(records), 'wrestler_count': len(groups),
              'sprite_sequence_count': len(set((r[0],r[1]) for r in records)),
              'sheet_count': len(pages), 'per_actor_frames': per_actor,
              'frame_index_sha256': hashlib.file_digest((out/'swfrm_frames.bin').open('rb'), 'sha256').hexdigest(),
              'native_status': 'source crop retrieval and canvas reconstruction; native combat bindings not certified',
              'art_status': 'original RetroMania pixels; SWF treatment not approved'}
    (out/'verification.json').write_text(json.dumps(report, indent=2)+'\n')
    return report

if __name__ == '__main__':
    p=argparse.ArgumentParser();p.add_argument('source_zip',type=Path);p.add_argument('output_dir',type=Path)
    args=p.parse_args();print(json.dumps(build(args.source_zip,args.output_dir),indent=2))
