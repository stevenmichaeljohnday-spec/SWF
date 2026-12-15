from __future__ import annotations
import tempfile
import unittest
from pathlib import Path
from cp433_compare_native import validate, EvidenceError
from cp433_attach_native_probe import attach

class NativeEvidenceTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.p=Path(self.temp.name)
        self.a=self.p/'a.log';self.b=self.p/'b.log'
        self.af=self.p/'a.ppm';self.bf=self.p/'b.ppm'
        self.tr='tr f0000 o0 (240,150,140) st=8005 mv=2C hp2=200\n'
        self.pair='SWF_NATIVE_PAIR_CONCURRENT frame=330 count=2 pair0=0/2:0x2c:45/71 pair1=1/3:0x31:56/68\n'
        self.a.write_text(self.tr)
        self.b.write_text(self.tr+self.pair)
        self.af.write_bytes(b'P6\n1 1\n255\n\x00\x00\x00')
        self.bf.write_bytes(self.af.read_bytes())
    def test_valid_real_trace_format_is_uncertified_2012(self):
        r=validate(self.a,self.b,self.af,self.bf,1,1)
        self.assertTrue(r['native_final_frame_byte_identical'])
        self.assertEqual(r['maximum_simultaneous_disjoint_native_pairs'],2)
        self.assertFalse(r['original_2012_art_in_native_match_verified'])
    def test_diverging_native_state_rejected(self):
        self.b.write_text(self.tr.replace('200','199')+self.pair)
        with self.assertRaisesRegex(EvidenceError,'diverged'):
            self.run_compare()
    def test_modified_frame_rejected(self):
        self.bf.write_bytes(self.af.read_bytes()[:-1]+b'\xff')
        with self.assertRaisesRegex(EvidenceError,'screenshots changed'):
            self.run_compare()
    def test_missing_parallel_moves_rejected(self):
        self.b.write_text(self.tr)
        with self.assertRaisesRegex(EvidenceError,'insufficient'):
            self.run_compare()
    def test_stolen_recipient_rejected(self):
        self.b.write_text(self.tr+self.pair.replace('1/3:','1/2:'))
        with self.assertRaisesRegex(EvidenceError,'overlapping'):
            self.run_compare()
    def test_duplicate_timestamp_rejected(self):
        self.b.write_text(self.tr+self.pair+self.pair)
        with self.assertRaisesRegex(EvidenceError,'time/count'):
            self.run_compare()
    def test_wrong_declared_pair_count_rejected(self):
        self.b.write_text(self.tr+self.pair.replace('count=2','count=3'))
        with self.assertRaisesRegex(EvidenceError,'incomplete'):
            self.run_compare()
    def test_incorrect_trace_line_count_rejected(self):
        with self.assertRaisesRegex(EvidenceError,'wrong number'):
            validate(self.a,self.b,self.af,self.bf,10,1)
    def test_only_scratch_marked_source_can_be_instrumented(self):
        engine=self.p/'native';(engine/'src').mkdir(parents=True)
        (engine/'src'/'core.c').write_text('#include "wf.h"\n\n    eng_hit_bookkeep(st);              /* 0x24090 (0xF510 epilogue) */\n')
        (engine/'src'/'rumble.c').write_text('/* protected */\n')
        tools=self.p/'tool';tools.mkdir()
        for name in ('wf_native_pair_audit.c','wf_native_pair_audit.h'):
            (tools/name).write_text('// standalone test fixture\n')
        with self.assertRaisesRegex(ValueError,'marker'):
            attach(engine,tools)
        (engine/'CP433_SCRATCH_ONLY').write_text('scratch only\n')
        old=(engine/'src'/'rumble.c').read_bytes()
        attach(engine,tools)
        self.assertEqual((engine/'src'/'rumble.c').read_bytes(),old)
        with self.assertRaisesRegex(ValueError,'already instrumented'):
            attach(engine,tools)
    def run_compare(self):
        return validate(self.a,self.b,self.af,self.bf,1,1)

if __name__=='__main__':unittest.main()
