#!/usr/bin/env python3
"""Attach an opt-in, read-only native submission observer to an EXPLICIT scratch clone.

Never use this against protected Golden Master or CP380 source directories.
"""
import argparse
import hashlib
from pathlib import Path
import shutil

FILES = (
    "wf_native_pair_observer.h", "wf_native_pair_observer.c",
    "wf_native_pair_engine_adapter.h", "wf_native_pair_engine_adapter.c",
)
HOOK = '    eng_hit_bookkeep(st);              /* 0x24090 (0xF510 epilogue) */'

def sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()

def attach(engine: Path, sources: Path) -> None:
    if not (engine / "CP441_SCRATCH_ONLY").is_file():
        raise RuntimeError("REFUSED: explicit CP441_SCRATCH_ONLY marker missing")
    if not engine.resolve().is_relative_to(Path("/mnt/data/CP441_scratch").resolve()):
        raise RuntimeError("REFUSED: target is not the isolated CP441_scratch clone")
    source = engine / "src" / "core.c"
    rumble = engine / "src" / "rumble.c"
    if not source.is_file() or not rumble.is_file():
        raise RuntimeError("REFUSED: native core or protected Rumble reference unavailable")
    for name in FILES:
        if (engine / "src" / name).exists() or not (sources / name).is_file():
            raise RuntimeError(f"REFUSED: destination exists or source missing: {name}")
    before = sha(rumble)
    original = source.read_text(encoding="utf-8")
    if original.count(HOOK) != 1 or '"wf_native_pair_engine_adapter.h"' in original:
        raise RuntimeError("REFUSED: native hook location ambiguous or already patched")
    patched = original.replace('#include "engine.h"',
        '#include "engine.h"\n#include "wf_native_pair_engine_adapter.h"', 1)
    patched = patched.replace(HOOK,
        HOOK + '\n    wf_native_pair_engine_tick(st, eng_rumble_armed()); /* CP441 opt-in observer only */', 1)
    for name in FILES:
        shutil.copyfile(sources / name, engine / "src" / name)
    source.write_text(patched, encoding="utf-8")
    if sha(rumble) != before:
        raise RuntimeError("FATAL: rumble source changed")
    print("CP441 scratch hook attached; rumble unchanged", before)

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("engine", type=Path)
    args = parser.parse_args()
    attach(args.engine, Path(__file__).resolve().parent)
