#!/usr/bin/env python3
"""CP431 native-pixel pose review candidates, never certified playable artwork."""
from __future__ import annotations
import argparse
import ctypes
import hashlib
import json
import shutil
import tempfile
from pathlib import Path
import numpy as np
from PIL import Image
from wf89_review_queue import ROSTER, ReviewEvidenceError, build_queue

WIDTH, HEIGHT, TILES = 256, 240, 16384

class PoseInfo(ctypes.Structure):
    _fields_ = [('selected_packet_count', ctypes.c_uint16),
                ('x0', ctypes.c_uint16), ('y0', ctypes.c_uint16),
                ('x1', ctypes.c_uint16), ('y1', ctypes.c_uint16),
                ('visible_pixels', ctypes.c_uint32),
                ('compositor_pixels_drawn', ctypes.c_uint32)]

def require(predicate: bool, reason: str) -> None:
    if not predicate:
        raise ReviewEvidenceError(reason)

def digest(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()

def source_words(path: Path, count: int) -> np.ndarray:
    raw = path.read_bytes()
    require(len(raw) == count * 2, 'source RAM byte count mismatch')
    return np.ascontiguousarray(np.frombuffer(raw, dtype='>u2'), dtype=np.uint16)

def tilebank(path: Path) -> np.ndarray:
    with np.load(path, allow_pickle=False) as archive:
        require('tiles' in archive.files, 'indexed original tilebank missing tiles')
        tiles = archive['tiles']
    require(tiles.shape == (TILES, 16, 16) and tiles.dtype == np.uint8,
            'tilebank must be exact 16384x16x16 uint8')
    require(not np.any(tiles > 15), 'source tiles contain invalid 4bpp index')
    return np.ascontiguousarray(tiles)

def _safe_snapshot(root: Path, name: str) -> Path:
    require(type(name) is str and name and Path(name).name == name and
            name not in ('.', '..') and '/' not in name and '\\' not in name,
            'unsafe screenshot basename')
    p = root / name
    require(p.is_file() and not p.is_symlink(), 'missing source screenshot')
    return p

def create_pose(capture_root: Path, audit_file: Path, csv_file: Path,
                roster_file: Path, queue_file: Path, selection_file: Path,
                tiles_path: Path, native_library: Path, output: Path) -> dict:
    require(not output.exists(), 'refusing to overwrite review output')
    queue = build_queue(capture_root, audit_file, csv_file, roster_file)
    provided = json.loads(queue_file.read_text())
    require(provided == queue, 'CP430 review queue is stale or tampered')
    selection = json.loads(selection_file.read_text())
    require(selection.get('schema') == 'swf.wf89.cp431.pose-selection.v1',
            'unrecognised pose selection schema')
    frame = selection.get('frame')
    who = selection.get('candidate_wrestler')
    indices = selection.get('packet_indices')
    note = selection.get('review_note')
    require(type(frame) is int and queue['source_frame_count'] > 0,
            'invalid selected frame')
    require(who in ROSTER, 'unknown candidate wrestler identity')
    require(isinstance(note, str) and len(note.strip()) >= 8,
            'source reviewer must describe pose evidence')
    require(isinstance(indices, list) and indices and len(indices) <= 102 and
            all(type(v) is int and 0 <= v < 102 for v in indices) and
            len(set(indices)) == len(indices), 'invalid/duplicate selected sprite packets')
    records = {p['packet']: p for t in queue['tracks']
               for p in t['frame_packet_refs'] if p['frame'] == frame}
    require(all(i in records for i in indices), 'selection includes nonexistent source sprite')
    selected_tracks = [t for t in queue['tracks'] if
                       any(p['frame'] == frame and p['packet'] in indices
                           for p in t['frame_packet_refs'])]
    require(not any(t['contains_ambiguous_packet'] for t in selected_tracks),
            'ambiguous source packet requires further capture before extraction')
    require(frame >= 0 and (capture_root / f'frame_{frame:06d}_sprite.bin').is_file(),
            'source frame is unavailable')
    screenshot = _safe_snapshot(capture_root, selection.get('reference_screenshot'))
    require(digest(screenshot) == selection.get('reference_screenshot_sha256'),
            'source screenshot hash mismatch')
    with Image.open(screenshot) as im:
        im.verify()
    with Image.open(screenshot) as im:
        require(im.size == (WIDTH, HEIGHT), 'source reference must be 256x240 pixels')
    tiles = tilebank(tiles_path)
    ram_path = capture_root / f'frame_{frame:06d}_sprite.bin'
    pal_path = capture_root / f'frame_{frame:06d}_palette.bin'
    ram = source_words(ram_path, 512)
    palette = source_words(pal_path, 384)
    native = ctypes.CDLL(str(native_library.resolve()))
    u16ptr = ctypes.POINTER(ctypes.c_uint16)
    u8ptr = ctypes.POINTER(ctypes.c_uint8)
    native.wf89_pose_render.argtypes = (
        u16ptr, ctypes.c_size_t, u16ptr, ctypes.c_size_t,
        u8ptr, ctypes.c_size_t, u16ptr, ctypes.c_size_t,
        u8ptr, ctypes.c_size_t, ctypes.POINTER(PoseInfo))
    native.wf89_pose_render.restype = ctypes.c_int
    selected = np.ascontiguousarray(indices, dtype=np.uint16)
    rgba = np.zeros((HEIGHT, WIDTH, 4), dtype=np.uint8)
    info = PoseInfo()
    code = native.wf89_pose_render(
        ram.ctypes.data_as(u16ptr), ram.size,
        palette.ctypes.data_as(u16ptr), palette.size,
        tiles.ctypes.data_as(u8ptr), TILES,
        selected.ctypes.data_as(u16ptr), selected.size,
        rgba.ctypes.data_as(u8ptr), rgba.size, ctypes.byref(info))
    require(code == 0, 'native original-pixel compositor rejected the pose')
    box = [info.x0, info.y0, info.x1, info.y1]
    require(info.selected_packet_count == len(indices) and
            info.visible_pixels > 0 and 0 <= box[0] < box[2] <= WIDTH and
            0 <= box[1] < box[3] <= HEIGHT,
            'C compositor returned impossible source-pixel bounds')
    report = {
        'schema': 'swf.wf89.cp431.source-pose-review.v1',
        'status': 'REVIEW_CANDIDATE_NOT_PLAYABLE',
        'candidate_wrestler_not_verified': who,
        'source_frame': frame, 'source_packet_indices': indices,
        'source_packet_track_ids': [t['source_track_id'] for t in selected_tracks],
        'unreviewed_overlap_may_remain': True,
        'review_note_unverified': note.strip(),
        'source_sprite_ram_sha256': digest(ram_path),
        'source_palette_ram_sha256': digest(pal_path),
        'source_tilebank_sha256': digest(tiles_path),
        'source_reference_screenshot_sha256': digest(screenshot),
        'source_native_compositor_sha256': digest(native_library),
        'source_review_queue_sha256': digest(queue_file),
        'native_source_bounds_half_open': box,
        'visible_source_pixels': int(info.visible_pixels),
        'selected_packets_composed': int(info.selected_packet_count),
        'canvas': [WIDTH, HEIGHT], 'native_animation_integrated': False,
        'source_wrestler_ownership_verified': False,
        'source_provenance_authenticated': False,
        'select_hud_portraits_verified': False,
        'actual_mixed_source_gameplay_verified': False,
        'original_pixels_only': True,
        'files': ['source_sprite_canvas.png', 'source_pose_candidate.png'],
    }
    output.parent.mkdir(parents=True, exist_ok=True)
    staged = Path(tempfile.mkdtemp(prefix='.cp431-pose-', dir=output.parent))
    try:
        rendered = Image.fromarray(rgba, 'RGBA')
        rendered.save(staged / 'source_sprite_canvas.png')
        rendered.crop(tuple(box)).save(staged / 'source_pose_candidate.png')
        (staged / 'source_pose_review.json').write_text(json.dumps(report, indent=2) + '\n')
        staged.rename(output)
    except BaseException:
        shutil.rmtree(staged, ignore_errors=True)
        raise
    return report

def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('capture-root', 'audit', 'packets', 'roster', 'queue', 'selection',
                'tiles', 'native-library', 'out'):
        parser.add_argument('--' + key, required=True, type=Path)
    a = parser.parse_args()
    report = create_pose(a.capture_root, a.audit, a.packets, a.roster,
                         a.queue, a.selection, a.tiles, a.native_library, a.out)
    print(json.dumps(report, indent=2))

if __name__ == '__main__':
    main()
