import importlib.util
import json
import pathlib
import tempfile
import unittest
ROOT=pathlib.Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('audit',ROOT/'composite_gate.py')
audit=importlib.util.module_from_spec(spec);spec.loader.exec_module(audit)
class CompositeTests(unittest.TestCase):
 def setUp(self):
  self.tmp=tempfile.TemporaryDirectory();self.dir=pathlib.Path(self.tmp.name)
  self.a=self.dir/'a.ppm';self.b=self.dir/'b.ppm';self.trace=self.dir/'events.jsonl'
  header=b'P6\n320 240\n255\n';base=bytearray(320*240*3)
  payload=base[:]
  for x in range(10,16):
   index=(20*320+x)*3;payload[index:index+3]=b'\xff\xaa\x11'
  self.a.write_bytes(header+payload);self.b.write_bytes(header+base)
  self.trace.write_text('\n'.join([json.dumps({'schema':'swf.native.sprite-emission.v1','certified_contact':False}),json.dumps({'frame':120,'actor':0,'wrestler':0,'partner':2,'pose':32825,'sx':160,'sy':80,'sprite_begin':320,'sprite_end':912,'paired_row':1})]))
 def tearDown(self):self.tmp.cleanup()
 def test_verified_composite(self):
  x=audit.audit(120,self.a,self.b,self.trace)
  self.assertEqual(x['differing_pixels'],6)
  self.assertEqual(x['combined_bounds_half_open'],[10,20,16,21])
  self.assertEqual(x['paired_victim_slots'],[2])
  self.assertFalse(x['gameplay_release_approved'])
 def test_wrong_frame_rejected(self):
  with self.assertRaises(ValueError):audit.audit(121,self.a,self.b,self.trace)
 def test_missing_mask_rejected(self):
  self.b.write_bytes(self.a.read_bytes())
  with self.assertRaises(ValueError):audit.audit(120,self.a,self.b,self.trace)
 def test_truncated_frame_rejected(self):
  self.a.write_bytes(b'P6\n320 240\n255\n'+b'\0')
  with self.assertRaises(ValueError):audit.audit(120,self.a,self.b,self.trace)
 def test_untrusted_trace_rejected(self):
  self.trace.write_text('{}\n{}')
  with self.assertRaises(ValueError):audit.audit(120,self.a,self.b,self.trace)
if __name__=='__main__':unittest.main()
