#!/usr/bin/env python3
"""Generate copyright-free small synthetic binary for Clang/Ghidra CI."""
import argparse
from pathlib import Path
from test_wf2012_animation_factory import fixture,mod
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('out',type=Path);a=p.parse_args()
    a.out.write_bytes(mod.packed(*fixture()))
