#!/usr/bin/env python3
"""Synthetic regression for the CP509 provenance split, no private donor artwork."""
import importlib.util, pathlib, tempfile,csv,json,sys
root=pathlib.Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('builder',root/'src/build_authored_timing_library.py')
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
assert m.default_at(0,30,0,10)=='0'
assert [m.default_at(t,30,0,10) for t in range(6)]==['0','0','1','1','2','2']
assert [m.default_at(t,1,1,10) for t in range(6)]==['0','1','2','3','4','5']
assert m.default_at(10,1,1,10)=='OUT_OF_SOURCE_RANGE'
assert m.default_at(600,1,0,10)=='OUT_OF_SOURCE_RANGE'
assert m.default_at(100000,0,0,2)=='0'
print('SWF509_SOURCE_DEFAULT_PROVENANCE_SYNTHETIC_PASS')
