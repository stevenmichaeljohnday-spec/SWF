from __future__ import annotations
import csv
import json
import os
import subprocess
import tempfile
import unittest
from pathlib import Path

from wf89_capture_sequence import audit
from wf89_review_queue import (ROSTER, ReviewEvidenceError, build_queue,
                               decode_enabled_source_packets)

BINARY = Path(os.environ.get('WF89_SEQUENCE_BINARY', '/tmp/wf89-cp430-sequence'))

def packet(x: int, y: int, tile: int = 42, bank: int = 3) -> bytes:
    xx, yy = (256 - (x + 16)) & 511, (256 - (y + 16)) & 511
    values = [yy & 255, 1 | (bank << 4) | ((yy >> 6) & 4) | ((xx >> 5) & 8),
              (tile >> 8) & 63, tile & 255, xx & 255]
    return b''.join(v.to_bytes(2, 'big') for v in values)

class ReviewQueueTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.capture = self.root / 'captures'
        self.capture.mkdir()
        for frame, x in ((100, 30), (101, 32), (102, 34)):
            (self.capture / f'frame_{frame:06d}_sprite.bin').write_bytes(
                packet(x, 60) + bytes(1014))
            (self.capture / f'frame_{frame:06d}_palette.bin').write_bytes(bytes(768))
        self.audit_path = self.root / 'audit.json'
        self.audit_path.write_text(json.dumps(audit(self.capture)) + '\n')
        roster = {'native_status': 'NOT_INTEGRATED', 'actors': [
            {'name': name, 'body_class': 'giant' if name == 'Andre the Giant' else 'standard',
             'source_composition_verified': False, 'palette_verified': False,
             'native_geometry_verified': False} for name in ROSTER
        ]}
        self.roster_path = self.root / 'roster.json'
        self.roster_path.write_text(json.dumps(roster) + '\n')
        self.csv_path = self.root / 'observations.csv'
        result = subprocess.run([str(BINARY), str(self.capture), '100', '102', '1'],
                                capture_output=True, text=True, check=True)
        self.csv_path.write_text(result.stdout)

    def run_queue(self):
        return build_queue(self.capture, self.audit_path, self.csv_path, self.roster_path)

    def modify_csv(self, fn):
        with self.csv_path.open(newline='') as stream:
            reader = csv.DictReader(stream)
            names, rows = reader.fieldnames, list(reader)
        fn(rows)
        with self.csv_path.open('w', newline='') as stream:
            writer = csv.DictWriter(stream, fieldnames=names)
            writer.writeheader()
            writer.writerows(rows)

    def test_hash_bound_three_frame_track_remains_unowned(self):
        result = self.run_queue()
        self.assertEqual(result['source_frame_count'], 3)
        self.assertEqual(result['source_packet_observations'], 3)
        self.assertEqual(result['provisional_tracks'], 1)
        self.assertEqual(result['tracks'][0]['observed_frames'], 3)
        self.assertEqual(result['tracks'][0]['first_frame'], 100)
        self.assertEqual(result['tracks'][0]['last_frame'], 102)
        self.assertEqual(result['native_wrestlers_certified'], 0)
        self.assertEqual(result['source_wrestler_ownership_verified'], 0)
        self.assertTrue(all(a['native_ready'] is False for a in result['roster']))
        self.assertIsNone(result['tracks'][0]['wrestler_identity'])
        self.assertFalse(result['source_genuine_provenance_authenticated'])

    def test_captured_source_tamper_rejected(self):
        path = self.capture / 'frame_000101_sprite.bin'
        data = bytearray(path.read_bytes())
        data[0] ^= 1
        path.write_bytes(data)
        with self.assertRaisesRegex(ReviewEvidenceError, 'hash changed'):
            self.run_queue()

    def test_missing_frame_or_palette_rejected(self):
        (self.capture / 'frame_000101_palette.bin').unlink()
        with self.assertRaisesRegex(ReviewEvidenceError, 'missing'):
            self.run_queue()

    def test_forged_native_tile_rejected(self):
        self.modify_csv(lambda rows: rows[0].__setitem__('tile', '93'))
        with self.assertRaisesRegex(ReviewEvidenceError, 'does not match'):
            self.run_queue()

    def test_suppressed_source_packet_rejected(self):
        self.modify_csv(lambda rows: rows.pop())
        with self.assertRaisesRegex(ReviewEvidenceError, 'omits/adds'):
            self.run_queue()

    def test_spoofed_owner_verified_rejected(self):
        self.modify_csv(lambda rows: rows[0].__setitem__('owner_verified', '1'))
        with self.assertRaisesRegex(ReviewEvidenceError, 'ownership'):
            self.run_queue()

    def test_duplicate_track_id_in_one_frame_rejected(self):
        self.modify_csv(lambda rows: rows.insert(0, dict(rows[0], packet='1')))
        with self.assertRaisesRegex(ReviewEvidenceError, 'reused source track ID'):
            self.run_queue()

    def test_native_track_teleport_rejected(self):
        self.modify_csv(lambda rows: rows[1].__setitem__('x', '200'))
        with self.assertRaisesRegex(ReviewEvidenceError, 'does not match'):
            self.run_queue()

    def test_unsupported_roster_certification_rejected(self):
        roster = json.loads(self.roster_path.read_text())
        roster['actors'][0]['source_composition_verified'] = True
        self.roster_path.write_text(json.dumps(roster))
        with self.assertRaisesRegex(ReviewEvidenceError, 'already-certified'):
            self.run_queue()

    def test_giant_class_invariant(self):
        roster = json.loads(self.roster_path.read_text())
        roster['actors'][-1]['body_class'] = 'standard'
        self.roster_path.write_text(json.dumps(roster))
        with self.assertRaisesRegex(ReviewEvidenceError, 'giant'):
            self.run_queue()

    def test_packet_geometry_matches_original_word_decode(self):
        packets = decode_enabled_source_packets(self.capture, 100)
        self.assertEqual(packets, {0: {'tile': 42, 'bank': 3, 'chain': 1,
                                       'x': 30, 'y': 60}})

if __name__ == '__main__':
    unittest.main()
