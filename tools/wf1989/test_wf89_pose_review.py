from __future__ import annotations
import hashlib
import json
import os
import subprocess
import tempfile
import unittest
from pathlib import Path
import numpy as np
from PIL import Image
from wf89_capture_sequence import audit
from wf89_review_queue import ROSTER, ReviewEvidenceError, build_queue
from wf89_pose_review import create_pose

C_SEQUENCE = Path(os.environ.get('WF89_SEQUENCE_BINARY', '/tmp/wf89-cp431-sequence'))
C_POSE = Path(os.environ.get('WF89_POSE_LIBRARY', '/tmp/libwf89-cp431-pose.so'))

def encode_packet(x, y, tile=42, bank=3):
    xx, yy = (256 - (x + 16)) & 511, (256 - (y + 16)) & 511
    vals = [yy & 255, 1 | (bank << 4) | ((yy >> 6) & 4) | ((xx >> 5) & 8),
            (tile >> 8) & 63, tile & 255, xx & 255]
    return b''.join(int(i).to_bytes(2, 'big') for i in vals)

class PoseReviewTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.captures = self.root / 'captures'
        self.captures.mkdir()
        for f, x in ((100, 30), (101, 32)):
            (self.captures / f'frame_{f:06d}_sprite.bin').write_bytes(
                encode_packet(x, 60) + bytes(1024-10))
            colour = np.zeros(384, dtype='>u2')
            colour[128 + 3*16 + 1] = 0x0321
            (self.captures / f'frame_{f:06d}_palette.bin').write_bytes(colour.tobytes())
        self.screenshot = self.captures / 'source_frame_000100_reference.png'
        Image.new('RGBA', (256, 240), (0, 0, 0, 255)).save(self.screenshot)
        self.audit = self.root / 'audit.json'
        self.audit.write_text(json.dumps(audit(self.captures)))
        self.csv = self.root / 'packets.csv'
        result = subprocess.run([str(C_SEQUENCE), str(self.captures), '100', '101', '1'],
                                check=True, text=True, capture_output=True)
        self.csv.write_text(result.stdout)
        self.roster = self.root / 'roster.json'
        self.roster.write_text(json.dumps({'native_status': 'NOT_INTEGRATED',
            'actors': [{'name': n, 'body_class': 'giant' if n == 'Andre the Giant' else 'standard',
                       'source_composition_verified': False,
                       'palette_verified': False, 'native_geometry_verified': False}
                       for n in ROSTER]}))
        self.queue = self.root / 'queue.json'
        self.queue.write_text(json.dumps(build_queue(self.captures, self.audit,
                                                     self.csv, self.roster)))
        self.tiles = self.root / 'tiles.npz'
        indexed = np.zeros((16384, 16, 16), dtype=np.uint8)
        indexed[42, 0, 1] = 1
        np.savez_compressed(self.tiles, tiles=indexed)
        self.selection = self.root / 'selection.json'
        self.source_selection = {
            'schema': 'swf.wf89.cp431.pose-selection.v1', 'frame': 100,
            'packet_indices': [0], 'candidate_wrestler': 'Hulk Hogan',
            'reference_screenshot': self.screenshot.name,
            'reference_screenshot_sha256': hashlib.sha256(self.screenshot.read_bytes()).hexdigest(),
            'review_note': 'Synthetic fixture: only tests the compiler contract.'
        }
        self.selection.write_text(json.dumps(self.source_selection))
        self.out = self.root / 'pose_out'

    def run_pose(self):
        return create_pose(self.captures, self.audit, self.csv, self.roster,
                           self.queue, self.selection, self.tiles, C_POSE, self.out)

    def test_exact_native_pixel_and_uncertified_metadata(self):
        report = self.run_pose()
        self.assertEqual(report['native_source_bounds_half_open'], [31,60,32,61])
        self.assertEqual(report['visible_source_pixels'], 1)
        self.assertEqual(report['source_packet_track_ids'], [1])
        self.assertFalse(report['native_animation_integrated'])
        self.assertFalse(report['source_wrestler_ownership_verified'])
        self.assertFalse(report['source_provenance_authenticated'])
        self.assertTrue(report['original_pixels_only'])
        self.assertEqual(Image.open(self.out/'source_pose_candidate.png').getpixel((0,0)),
                         (17,34,51,255))
        self.assertEqual(Image.open(self.out/'source_sprite_canvas.png').getpixel((100,60))[3],0)

    def test_output_collision_is_rejected(self):
        self.run_pose()
        with self.assertRaisesRegex(ReviewEvidenceError,'overwrite'):
            self.run_pose()

    def test_stale_queue_rejected(self):
        queue = json.loads(self.queue.read_text())
        queue['native_wrestlers_certified'] = 8
        self.queue.write_text(json.dumps(queue))
        with self.assertRaisesRegex(ReviewEvidenceError, 'stale or tampered'):
            self.run_pose()

    def test_altered_capture_bytes_rejected(self):
        p = self.captures/'frame_000100_palette.bin'
        data = bytearray(p.read_bytes());data[0] ^= 1;p.write_bytes(data)
        with self.assertRaisesRegex(ReviewEvidenceError, 'hash changed'):
            self.run_pose()

    def test_screenshot_hash_rejected(self):
        self.source_selection['reference_screenshot_sha256'] = 'a'*64
        self.selection.write_text(json.dumps(self.source_selection))
        with self.assertRaisesRegex(ReviewEvidenceError, 'screenshot hash'):
            self.run_pose()

    def test_invalid_or_duplicated_packet_rejected(self):
        for indices in ([0,0], [999], [1], []):
            with self.subTest(indices=indices):
                self.source_selection['packet_indices'] = indices
                self.selection.write_text(json.dumps(self.source_selection))
                with self.assertRaises(ReviewEvidenceError):
                    self.run_pose()

    def test_native_blank_art_rejected(self):
        with np.load(self.tiles) as orig:
            tiles = orig['tiles'].copy()
        tiles[42,0,1] = 0
        np.savez_compressed(self.tiles, tiles=tiles)
        with self.assertRaisesRegex(ReviewEvidenceError, 'compositor rejected'):
            self.run_pose()

    def test_native_colour_bank_from_original_palette(self):
        report = self.run_pose()
        self.assertEqual(report['candidate_wrestler_not_verified'],'Hulk Hogan')
        self.assertEqual(report['source_packet_indices'],[0])
        self.assertEqual(len(report['source_tilebank_sha256']),64)

if __name__ == '__main__':
    unittest.main()
