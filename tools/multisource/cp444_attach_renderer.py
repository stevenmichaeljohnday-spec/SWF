#!/usr/bin/env python3
"""Attach opt-in 38-wrestler source-art preview to an EXPLICIT CP444 native scratch clone.

Never runs against Golden Master, original CP380 or other source dirs.
The preview reads source-only animations and never overrides native combat.
"""
from pathlib import Path
import argparse
import hashlib
import shutil

FILES=("wf_source_anim_runtime.h","wf_source_anim_runtime.c",
       "wf_source_compositor.h","wf_source_compositor.c",
       "wf_source_native_preview.h","wf_source_native_preview.c")
ANCHOR="    wf_video_draw(pixels, pitch);"
SPRITE_ANCHOR='            if (getenv("WF_ONLYROW") && e[i].row != (unsigned)atoi(getenv("WF_ONLYROW")))'

def attach(engine:Path,tool:Path):
    engine=engine.resolve()
    scratch=Path('/mnt/data/CP444_scratch').resolve()
    if not engine.is_relative_to(scratch) or not (scratch/'CP444_SCRATCH_ONLY').is_file():
        raise RuntimeError('REFUSED: scratch-only directory and marker are mandatory')
    render=engine/'src/render.c'
    sprite=engine/'src/sprite.c'
    rumble=engine/'src/rumble.c'
    if not render.is_file() or not rumble.is_file() or not sprite.is_file():
        raise RuntimeError('REFUSED: native render/sprite or protected Rumble source missing')
    before=hashlib.sha256(rumble.read_bytes()).hexdigest()
    source=render.read_text()
    source_sprite=sprite.read_text()
    if source.count(ANCHOR)!=1 or 'wf_source_native_preview.h' in source:
        raise RuntimeError('REFUSED: ambiguous render hook or previously patched file')
    if source_sprite.count(SPRITE_ANCHOR)!=1 or 'wf_source_native_preview.h' in source_sprite:
        raise RuntimeError('REFUSED: ambiguous sprite hook or previously patched file')
    for filename in FILES:
        if not (tool/filename).is_file() or (engine/'src'/filename).exists():
            raise RuntimeError('REFUSED: source missing or destination exists: '+filename)
    source=source.replace('#include "engine.h"',
        '#include "engine.h"\n#include "wf_source_native_preview.h"',1)
    source=source.replace(ANCHOR, ANCHOR+'\n    wf_source_native_preview_draw(st,pixels,(unsigned)wf_view_w(),(unsigned)wf_view_h()); /* CP444 lab only */',1)
    source_sprite=source_sprite.replace('#include "engine.h"',
        '#include "engine.h"\n#include "wf_source_native_preview.h"',1)
    source_sprite=source_sprite.replace(SPRITE_ANCHOR,
        '            if (e[i].oi >= 0 && wf_source_native_preview_should_replace(st,e[i].oi))\n'
        '                continue; /* CP444 lab: replace only if authentic source PNG verified */\n'
        +SPRITE_ANCHOR,1)
    for filename in FILES:
        shutil.copy2(tool/filename,engine/'src'/filename)
    render.write_text(source)
    sprite.write_text(source_sprite)
    after=hashlib.sha256(rumble.read_bytes()).hexdigest()
    if after!=before:raise RuntimeError('FATAL: Royal Rumble source changed')
    print('CP444 native scratch renderer attached; Rumble source SHA256 unchanged:',after)

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('engine',type=Path)
    a=p.parse_args()
    attach(a.engine,Path(__file__).resolve().parent)
