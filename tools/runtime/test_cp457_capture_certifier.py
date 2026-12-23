"""Offline reproducible test suite. Only optional real ROM test uses private source."""
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
sys.path.insert(0,str(Path(__file__).resolve().parent))
from cp457_capture_certifier import audit_capture, audit_rom

ROM=Path('/mnt/data/swf_cp453/private/recovered/wwfsstaru7.zip')
MOCK_ROM={"rom_variant":"synthetic_fixture_only","rom_archive_sha256":"0"*64,
          "chip_count":0,"chips":{},"mame_original_set_match":False}

class TestCapture(unittest.TestCase):
 def setUp(self):
  self.tmp=tempfile.TemporaryDirectory()
  self.root=Path(self.tmp.name)
  header={'schema':1,'type':'header','driver':'wwfsstaru7',
          'clock':'emulated_time_us','sprite_address':'0x100000',
          'sprite_bytes':1024,'palette_address':'0x140000','palette_bytes':768,
          'screen_flipped':None,'source_identity':'runtime_needs_rom_sha_verification'}
  frames=[]
  for i in range(4):
   sprite=bytearray(1024)
   # Record 0, big-endian word1 low byte includes the enable flag.
   sprite[3]=1
   sprite[9]=i
   (self.root/f'sprite_{i:06d}.bin').write_bytes(sprite)
   (self.root/f'palette_{i:06d}.bin').write_bytes(bytes(768))
   frames.append({'type':'frame','index':i,'emulated_us':1+i*16667,
                  'sprite_file':f'sprite_{i:06d}.bin','palette_file':f'palette_{i:06d}.bin'})
  self.header=header;self.frames=frames
  self.write()
 def tearDown(self):self.tmp.cleanup()
 def write(self):
  entries=[self.header,*self.frames,{'type':'footer','total_frames':len(self.frames)}]
  (self.root/'manifest.ndjson').write_text(''.join(json.dumps(x)+'\n' for x in entries))
 def audit(self):
  # The mock is confined to tests. Public API never accepts a substitute ROM hash.
  with patch('cp457_capture_certifier.audit_rom',return_value=MOCK_ROM):
   return audit_capture(self.root,'/no/rom',4)
 def test_four_frame_timeline_counts(self):
  result=self.audit()
  self.assertEqual(result['frame_count'],4)
  self.assertEqual(result['sprite_change_transitions'],3)
  self.assertEqual(result['palette_change_transitions'],0)
  self.assertEqual(result['frames_with_enabled_sprite_records'],4)
  self.assertFalse(result['original_mame_run_certified'])
 def test_refuse_invalid_rom(self):
  p=self.root/'wrong.zip';p.write_bytes(b'wrong source')
  with self.assertRaises(ValueError):audit_rom(p)
 def test_refuse_truncated_ram(self):
  (self.root/'palette_000002.bin').write_bytes(b'\x00')
  with self.assertRaises(ValueError):self.audit()
 def test_refuse_duplicate_frame(self):
  self.frames[1]['index']=0;self.write()
  with self.assertRaises(ValueError):self.audit()
 def test_refuse_duplicate_timestamp(self):
  self.frames[1]['emulated_us']=self.frames[0]['emulated_us'];self.write()
  with self.assertRaises(ValueError):self.audit()
 def test_refuse_unsafe_filename(self):
  self.frames[0]['sprite_file']='../../master.zip';self.write()
  with self.assertRaises(ValueError):self.audit()
 def test_refuse_missing_footer(self):
  (self.root/'manifest.ndjson').write_text(json.dumps(self.header)+'\n')
  with self.assertRaises(ValueError):self.audit()
 def test_refuse_symlink_snapshot(self):
  p=self.root/'sprite_000002.bin';p.unlink();p.symlink_to(self.root/'sprite_000000.bin')
  with self.assertRaises(ValueError):self.audit()
 def test_source_snapshots_unchanged(self):
  before=(self.root/'sprite_000001.bin').read_bytes()
  self.audit()
  self.assertEqual(before,(self.root/'sprite_000001.bin').read_bytes())
 def test_private_authenticated_rom_when_available(self):
  if not ROM.is_file():self.skipTest('Private user-owned source not mounted in GitHub CI')
  result=audit_capture(self.root,ROM,4)
  self.assertEqual(result['source_rom']['chip_count'],14)
  self.assertEqual(result['source_rom']['rom_archive_sha256'],
   '93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6')

if __name__=='__main__':unittest.main(verbosity=2)
