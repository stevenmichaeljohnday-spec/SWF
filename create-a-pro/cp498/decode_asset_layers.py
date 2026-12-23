#!/usr/bin/env python3
"""SWF CP498: source-backed GM room asset placements, no modification to donor.

Every pointer and sprite index is checked against original data.win; semantic
labels are deliberately restricted to fields independently supported by tables.
"""
import csv
import hashlib
import json
import struct
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
source = Path(sys.argv[1]).read_bytes()
u32 = lambda pos: struct.unpack_from('<I', source, pos)[0]
i32 = lambda pos: struct.unpack_from('<i', source, pos)[0]
assert source[:4] == b'FORM' and u32(4) + 8 == len(source)
chunks = {}
offset = 8
while offset < len(source):
    length = u32(offset + 4)
    end = offset + 8 + length
    assert end <= len(source)
    chunks[source[offset:offset+4]] = (offset+8, end)
    offset = end
assert offset == len(source)
strings_start, strings_end = chunks[b'STRG']
sprites_start, sprites_end = chunks[b'SPRT']
sprite_total = u32(sprites_start)
assert sprites_start+4+sprite_total*4 < sprites_end

def string_at(pos):
    assert strings_start <= pos < strings_end
    end = source.index(b'\0', pos, strings_end)
    return source[pos:end].decode('utf-8')

def sprite_name(idx):
    assert 0 <= idx < sprite_total
    sprite_ptr = u32(sprites_start+4+idx*4)
    assert sprites_start < sprite_ptr < sprites_end
    return string_at(u32(sprite_ptr))

layers = list(csv.DictReader((ROOT/'layers.csv').open(newline='')))
records = []
groups = []
for r in layers:
    if int(r['type']) != 3:
        continue
    off = int(r['offset'])+48
    total_bytes = int(r['record_bytes'])-48
    assert source[off:off+total_bytes].hex() == r['payload_hex']
    count = u32(off+16)
    assert 0 < count < 10000
    assert total_bytes == 24+48*count, (r['room'], r['name'], total_bytes, count)
    # The first fields are internal pointer-range metadata, NOT the artwork.
    assert u32(off) == off+12
    assert u32(off+4) == off+16
    assert u32(off+8) == off+total_bytes-4
    assert u32(off+12) == 0
    assert u32(off+total_bytes-4) == 0
    group_records = 0
    for i in range(count):
        element = u32(off+20+4*i)
        assert element == off+20+4*count+44*i
        graphic_strptr, sprite_idx, x, y, scale_x, scale_y, blend, alpha, f8, f9, f10 = struct.unpack_from('<IIii ff I f fff', source, element)
        assert graphic_strptr < len(source)
        graphic = string_at(graphic_strptr)
        sprite = sprite_name(sprite_idx)
        assert sprite.startswith('spr_')
        row = dict(room_id=int(r['room_id']), room=r['room'], layer_id=int(r['layer_id']), layer=r['name'],
                   placement_index=i, source_offset=element, graphic_source=graphic,
                   sprite_id=sprite_idx, sprite=sprite, x=x, y=y,
                   scale_x=scale_x, scale_y=scale_y,
                   blend_hex=f'{blend:08x}', alpha=alpha,
                   remaining_float_0=f8, remaining_float_1=f9, remaining_float_2=f10)
        records.append(row)
        group_records += 1
    groups.append(dict(room=r['room'], layer=r['name'], instances=group_records, offset=off))
assert len(groups) == 14 and len(records) == 107
assert len({x['source_offset'] for x in records}) == len(records)
with (ROOT/'asset_placements.csv').open('w', newline='') as f:
    writer = csv.DictWriter(f, fieldnames=list(records[0]))
    writer.writeheader()
    writer.writerows(records)
with (ROOT/'asset_layer_groups.csv').open('w', newline='') as f:
    writer = csv.DictWriter(f, fieldnames=list(groups[0]))
    writer.writeheader()
    writer.writerows(groups)
report = dict(source_sha256=hashlib.sha256(source).hexdigest(), sprite_table_count=sprite_total,
              verified_asset_layers=len(groups), verified_asset_placements=len(records),
              distinct_sprite_ids=len(set(x['sprite_id'] for x in records)),
              distinct_rooms=len(set(x['room_id'] for x in records)),
              all_graphic_string_pointers_resolved=True, all_sprites_resolved=True,
              layer_distribution=dict(Counter(x['layer'] for x in records)),
              note='Source sprite IDs and positions verified; visual compositing and runtime animation not certified.')
(ROOT/'asset_layer_verification.json').write_text(json.dumps(report, indent=2)+'\n')
print(json.dumps(report, indent=2))
