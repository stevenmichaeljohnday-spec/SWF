import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
import cp456_preflight as mod

class CP456PreflightTests(unittest.TestCase):
    def test_missing_binary_fail_closed(self):
        d = Path(tempfile.gettempdir()) / 'nothing_4541545'
        with patch('cp456_preflight.shutil.which', return_value=None):
            r = mod.inspect(d, d)
        self.assertFalse(r['capture_ready'])
        self.assertFalse(r['runtime']['mame']['loader_usable'])
        self.assertFalse(r['runtime']['ghidra']['headless_verified'])

    def test_real_source_sha(self):
        with tempfile.TemporaryDirectory() as t:
            p = Path(t) / 'rom.zip'
            p.write_bytes(b'test')
            with patch('cp456_preflight.shutil.which', return_value=None):
                r = mod.inspect(Path(t) / 'missing_mame', p)
            self.assertFalse(r['source_rom']['matches_cp453_source'])
            self.assertEqual(r['source_rom']['sha256'], mod.sha256(p))

    def test_pins_real_missing_libs(self):
        s = '\tlibpugixml.so.1 => not found\n\tlibjpeg.so.8 => not found\n'
        with tempfile.TemporaryDirectory() as t:
            p = Path(t)/'mame';p.write_bytes(b'fake')
            with patch('cp456_preflight.run', side_effect=lambda a, timeout=20: {'exit_code':0,'output':s if a[0]=='ldd' else ''}),patch('cp456_preflight.shutil.which',return_value=None):
                result=mod.inspect(p,Path(t)/'missing_rom')
            self.assertEqual(result['runtime']['mame']['missing_libraries'],['libjpeg.so.8','libpugixml.so.1'])
            self.assertFalse(result['runtime']['mame']['driver_verified'])

    def test_java25_vs_java21(self):
        with tempfile.TemporaryDirectory() as t:
            p=Path(t)/'mame';p.write_bytes(b'fake')
            with patch('cp456_preflight.shutil.which',side_effect=lambda x: '/usr/bin/java' if x=='java' else None),patch('cp456_preflight.run',side_effect=lambda a,timeout=20:{'exit_code':0,'output':'openjdk version "21.0.7"' if a[0].endswith('/java') else 'libfoo.so => not found'}):
                r=mod.inspect(p,Path(t)/'missing_rom')
            self.assertFalse(r['runtime']['ghidra']['java_25_compatible'])
            self.assertEqual(r['runtime']['ghidra']['java_major'],21)

if __name__ == '__main__':unittest.main()
