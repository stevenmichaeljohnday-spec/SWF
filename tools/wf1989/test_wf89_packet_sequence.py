from __future__ import annotations
import os
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BINARY = Path(os.environ.get('WF89_SEQUENCE_BINARY', ROOT / 'wf89_packet_sequence'))

def packet(x: int, y: int, tile: int, bank: int) -> bytes:
    xx = (256-(x+16)) & 511
    yy = (256-(y+16)) & 511
    words = [yy & 255, 1 | (bank<<4) | ((yy>>6)&4) | ((xx>>5)&8),
             (tile>>8)&63, tile&255, xx&255]
    return b''.join(n.to_bytes(2, 'big') for n in words)

class SequenceCLITests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.folder = Path(self.tmp.name)
        for frame, x in [(100,30),(101,32),(102,34)]:
            raw = packet(x,60,42,3) + bytes(1024-10)
            (self.folder / f'frame_{frame:06d}_sprite.bin').write_bytes(raw)
            (self.folder / f'frame_{frame:06d}_palette.bin').write_bytes(bytes(768))

    def run_cli(self, *args):
        return subprocess.run([str(BINARY),str(self.folder),*map(str,args)],capture_output=True,text=True)

    def test_stable_tracks_across_actual_binary_layout(self):
        result=self.run_cli(100,102,1)
        self.assertEqual(result.returncode,0,result.stderr)
        rows=result.stdout.strip().splitlines()
        self.assertEqual(len(rows),4)
        self.assertEqual([row.split(',')[2] for row in rows[1:]], ['1']*3)
        self.assertEqual([row.split(',')[8] for row in rows[1:]], ['1','2','3'])
        self.assertTrue(all(row.endswith(',0') for row in rows[1:]))

    def test_missing_frame_rejected(self):
        (self.folder/'frame_000101_sprite.bin').unlink()
        result=self.run_cli(100,102,1)
        self.assertNotEqual(result.returncode,0)
        self.assertIn('unavailable',result.stderr)

    def test_invalid_ranges(self):
        for args in [(102,100,1),(100,102,0),(100,102,3),('-1',102,1)]:
            with self.subTest(args=args):
                self.assertEqual(self.run_cli(*args).returncode,2)

    def test_short_file_rejected(self):
        (self.folder/'frame_000101_sprite.bin').write_bytes(bytes(10))
        self.assertEqual(self.run_cli(100,102,1).returncode,1)

if __name__ == '__main__':
    unittest.main()
