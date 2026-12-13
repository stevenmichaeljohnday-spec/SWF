#!/usr/bin/env python3
"""Synthetic, self-contained tests. No RetroMania binaries or artwork required."""
import struct
import unittest
from reference_audit import audit

def make_game(symbol=b"gml_Script_state_wrestler_kick_out"):
    # FORM header (8), STRG chunk header (8), table (8), string entry.
    payload=struct.pack("<II",1,24)+struct.pack("<I",len(symbol))+symbol
    chunk=b"STRG"+struct.pack("<I",len(payload))+payload
    return b"FORM"+struct.pack("<I",len(chunk))+chunk

class ReferenceAuditTests(unittest.TestCase):
    def test_one_symbol(self):
        x=audit(make_game())
        self.assertEqual(x["wrestler_state_symbol_count"],1)
        self.assertEqual(x["mechanics"]["kickout"]["symbol_count"],1)
        self.assertEqual(x["declared_strings"],1)
    def test_corrupt_length(self):
        b=bytearray(make_game())
        b[4:8]=b"\x00\x00\x00\x00"
        with self.assertRaises(ValueError):audit(b)
    def test_out_of_bounds_string_pointer(self):
        b=bytearray(make_game())
        b[20:24]=struct.pack("<I",9999999)
        with self.assertRaises(ValueError):audit(b)
    def test_corrupt_chunk_size(self):
        b=bytearray(make_game())
        b[12:16]=struct.pack("<I",9999999)
        with self.assertRaises(ValueError):audit(b)
if __name__=="__main__":
    unittest.main()
