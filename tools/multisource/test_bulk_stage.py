#!/usr/bin/env python3
"""Read-only regression for actual 2012 source pixel imports and 1989 packs."""
from pathlib import Path
import hashlib
import importlib.util
import json
import os
import subprocess
import sys
import tempfile
import unittest
import zipfile
from PIL import Image

script=Path(__file__).with_name('bulk_stage.py')
spec=importlib.util.spec_from_file_location('cp442_bulk_stage',script)
mod=importlib.util.module_from_spec(spec)
spec.loader.exec_module(mod)

class TestBulkStage(unittest.TestCase):
    def test_rejects_malformed_sst(self):
        with self.assertRaises(ValueError): mod.decode_sst(b'fake')
        with self.assertRaises(ValueError): mod.decode_sst(b'\x00tss\x01\x00'+b'\x00'*1000)
        with self.assertRaises(ValueError): mod.validate_archive_name('../escape.sst')

    def test_source_scale(self):
        assert mod.scale41(100)==41
        assert mod.scale41(101)==41
        assert mod.scale41(103)==42
        assert mod.scale41(1)==1

    def test_candidate_families(self):
        self.assertEqual(mod.classify('tagout_b.sst'),'tag')
        self.assertEqual(mod.classify('Randy Savage Entrance_2.sst'),'presentation')
        self.assertEqual(mod.classify('walk_a.sst'),'locomotion')
        self.assertEqual(mod.group_name('Randy Savage Entrance_2.sst'),'randy savage entrance')

    def test_nested_2012_two_wrestler_batches(self):
        import io
        import struct
        # Two source archives, matching the real multi-part container shape.
        header=b"\0tss\1\0"+struct.pack("<HIIH",0x4b6d,2,1,0x43)+b"\x00\x00"
        palette=struct.pack("<128H",*(0xffff if i==1 else 0 for i in range(128)))
        sst=header+palette+b"\x01\x01"
        with tempfile.TemporaryDirectory() as d:
            root=Path(d)
            for actor in ("00_Randy Savage", "03_Hawk"):
                buf=io.BytesIO()
                with zipfile.ZipFile(buf,"w") as nested:
                    nested.writestr("idle.sst",sst)
                rows,groups,_=mod.stage_2012(buf.getvalue(),actor,root,True,actor+"/wrestler.zip")
                self.assertEqual(len(rows),1)
                self.assertEqual(len(groups),1)
                self.assertEqual(rows[0]['source_archive'], actor+'/wrestler.zip')
            self.assertEqual(len(list((root/'private-wf2012/frames').glob('*.png'))),2)
            with zipfile.ZipFile(root/'test-all.zip','w') as output:
                for actor in ('00_Randy Savage','03_Hawk'):
                    buf=io.BytesIO()
                    with zipfile.ZipFile(buf,'w') as nested: nested.writestr('idle.sst',sst)
                    mod.stage_2012(buf.getvalue(),actor,root,False,actor+'/wrestler.zip',output)
            with zipfile.ZipFile(root/'test-all.zip') as bundle:
                self.assertEqual(len(bundle.namelist()),2)
                self.assertIsNone(bundle.testzip())

    def test_retro_gamemaker_strg_bounded(self):
        import struct
        name=b"gml_Script_state_wrestler_climb_cage"
        # FORM header (8), STRG chunk header (8), STRG count (4), pointer (4).
        chunk=struct.pack('<II',1,24)+struct.pack('<I',len(name))+name
        data=b'FORM'+struct.pack('<I',8+len(chunk))+b'STRG'+struct.pack('<I',len(chunk))+chunk
        with tempfile.TemporaryDirectory() as d:
            f=Path(d)/'data.win';f.write_bytes(data)
            rows,note=mod.retro_evidence(f)
            self.assertEqual(len(rows),1)
            self.assertEqual(rows[0]['candidate_family'],'environment')
            self.assertIn('STRG',note)
            f.write_bytes(b'BAD'+data[3:])
            with self.assertRaises(ValueError): mod.retro_evidence(f)

    def test_real_source_batch(self):
        if not (os.getenv('SWF_CP442_2012') and os.getenv('SWF_CP442_1989')):
            self.skipTest('private sources intentionally absent from public CI')
        source=Path(os.environ['SWF_CP442_2012']); superstars=Path(os.environ['SWF_CP442_1989'])
        with tempfile.TemporaryDirectory() as t:
            t=Path(t)
            args=type('Args',(),dict(wf2012=[source],actor=['Randy Savage'],part=[],wf1989=superstars,
                private=t/'private',output=t/'metadata',retro_data_win=None,emit_frames=True,emit_zip=False))()
            data=mod.build(args)
            self.assertEqual(data['source_2012']['source_frames_decoded'],608)
            self.assertEqual(data['source_1989']['verified_native_pack_files'],2)
            self.assertEqual(data['source_retro']['named_symbols_in_this_reviewed_catalogue'],11)
            self.assertEqual(sum(data['source_2012']['family_counts'].values()),608)
            rows=json.loads((t/'metadata/wf2012_frame_index.json').read_text())
            assert len(rows)==608
            with zipfile.ZipFile(source) as z:
                for row in rows:
                    inp=mod.decode_sst(z.read(row['asset']))
                    expected=inp.resize(tuple(row['staged_dimensions']),Image.Resampling.NEAREST)
                    output=Image.open(t/'private'/row['private_frame_path']).convert('RGBA')
                    self.assertEqual(expected.tobytes(),output.tobytes())
            self.assertEqual(len(list((t/'private/private-wf2012/frames').glob('*.png'))),608)
            self.assertEqual(len(list((t/'private/private-wf1989/wrestlers').glob('*.pak'))),2)
            self.assertEqual(len((t/'metadata/wf_bulk_stage.tsv').read_text().splitlines()),628)

if __name__=='__main__':
    unittest.main()
