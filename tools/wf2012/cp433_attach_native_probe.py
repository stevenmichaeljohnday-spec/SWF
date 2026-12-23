#!/usr/bin/env python3
"""Patch an ISOLATED native-engine source copy, never a protected source.

Caller must designate a throwaway directory. Original source is modified only
inside that scratch copy; no ROM or Royal Rumble changes permitted.
"""
from __future__ import annotations
import argparse
import hashlib
import shutil
from pathlib import Path

SRC_FILES = ('wf_native_pair_audit.c', 'wf_native_pair_audit.h')
INCLUDE_ANCHOR = '#include "wf.h"\n'
CALL_ANCHOR = '    eng_hit_bookkeep(st);              /* 0x24090 (0xF510 epilogue) */'

def attach(native: Path, tool: Path) -> dict:
    native = native.resolve()
    tool = tool.resolve()
    if not native.is_dir() or not tool.is_dir() or not (native/'src'/'core.c').is_file() or not (native/'src'/'rumble.c').is_file():
        raise ValueError('missing native scratch sources')
    if not (native/'CP433_SCRATCH_ONLY').is_file():
        raise ValueError('missing CP433_SCRATCH_ONLY marker: refusing to patch')
    core = native/'src'/'core.c'
    old = core.read_text()
    if '#include "wf_native_pair_audit.h"' in old:
        raise ValueError('already instrumented')
    if old.count(INCLUDE_ANCHOR) != 1 or old.count(CALL_ANCHOR) != 1:
        raise ValueError('native source anchors changed; refusing to patch')
    before = {name: hashlib.sha256((native/'src'/name).read_bytes()).hexdigest()
              for name in ('core.c','rumble.c')}
    new = old.replace(INCLUDE_ANCHOR,
                      INCLUDE_ANCHOR + '#include "wf_native_pair_audit.h"\n')
    new = new.replace(CALL_ANCHOR,
                      '    wf_native_pair_audit_tick(st);  /* CP433 read-only scratch observer */\n'+CALL_ANCHOR)
    for name in SRC_FILES:
        source = tool/name
        if not source.is_file() or (native/'src'/name).exists():
            raise ValueError('source missing or destination exists')
    for name in SRC_FILES:
        shutil.copy2(tool/name, native/'src'/name)
    core.write_text(new)
    after = {name: hashlib.sha256((native/'src'/name).read_bytes()).hexdigest()
             for name in ('core.c','rumble.c')}
    assert before['rumble.c'] == after['rumble.c']
    return {'core_before_sha256':before['core.c'], 'core_after_sha256':after['core.c'],
            'rumble_sha256_unchanged':before['rumble.c']}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--native-scratch',type=Path,required=True)
    p.add_argument('--tool-source',type=Path,default=Path(__file__).resolve().parent)
    a=p.parse_args();print(attach(a.native_scratch,a.tool_source))
if __name__=='__main__': main()
