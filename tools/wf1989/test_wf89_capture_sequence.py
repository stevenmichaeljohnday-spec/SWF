from __future__ import annotations
import tempfile
import unittest
from pathlib import Path
from wf89_capture_sequence import audit

class CaptureAuditTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.folder = Path(self.temp.name)
        for f in (100, 101, 102):
            (self.folder / f'frame_{f:06d}_sprite.bin').write_bytes(bytes([f & 255]) * 0x400)
            (self.folder / f'frame_{f:06d}_palette.bin').write_bytes(bytes([f & 255]) * 0x300)

    def test_complete_sequence_is_pending_only(self):
        report = audit(self.folder)
        self.assertEqual(report['frame_count'], 3)
        self.assertEqual(report['frame_period'], 1)
        self.assertEqual(report['wrestler_ownership_verified'], 0)
        self.assertFalse(report['native_mixed_source_gameplay_verified'])
        self.assertEqual(len(report['frames'][0]['assets']['sprite']['sha256']), 64)

    def test_missing_frame(self):
        (self.folder / 'frame_000101_sprite.bin').unlink()
        (self.folder / 'frame_000101_palette.bin').unlink()
        with self.assertRaisesRegex(ValueError, 'missing/extra'):
            audit(self.folder)

    def test_missing_palette(self):
        (self.folder / 'frame_000101_palette.bin').unlink()
        with self.assertRaisesRegex(ValueError, 'incomplete'):
            audit(self.folder)

    def test_invalid_size(self):
        (self.folder / 'frame_000101_sprite.bin').write_bytes(b'bad')
        with self.assertRaisesRegex(ValueError, 'size mismatch'):
            audit(self.folder)

    def test_interval_and_period(self):
        report = audit(self.folder, first=100, last=102, period=1)
        self.assertEqual(report['first_frame'], 100)
        with self.assertRaises(ValueError):
            audit(self.folder, period=2)
        with self.assertRaises(ValueError):
            audit(self.folder, first=100, last=200)

    def test_unknown_capture_name(self):
        (self.folder / 'frame_what_sprite.bin').write_bytes(b'bad')
        with self.assertRaisesRegex(ValueError, 'unrecognised'):
            audit(self.folder)

if __name__ == '__main__':
    unittest.main()
