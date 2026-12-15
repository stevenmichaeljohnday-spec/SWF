#!/usr/bin/env python3
"""Apply CP495 only to a fresh *copy* of the user-owned CP125 native source.

The Golden Master source tree is never edited. No ROMs or licensed artwork
are imported into a public repository or emitted as part of this patch.
"""
import argparse
from pathlib import Path
import shutil


def patch_main(text: str) -> str:
    anchor = '#include "keymap.h"'
    body = '''#include "keymap.h"
/* CP495 OPTIONAL observer; disabled unless explicitly requested.  The
 * original eng_update() remains the sole authority for game simulation. */
#include "swfrm_host_tick.h"
static swfrm_host_hook swfrm_engine_observer;
static void swfrm_observer_report(void) {
    if (swfrm_engine_observer.enabled)
        fprintf(stderr, "SWFRM_CP495_OBSERVER native_frames=%llu accepted=%llu refused=%llu repaired=%llu\\n",
            (unsigned long long)swfrm_engine_observer.engine_ticks,
            (unsigned long long)swfrm_engine_observer.accepted,
            (unsigned long long)swfrm_engine_observer.refused,
            (unsigned long long)swfrm_engine_observer.rollback_repairs);
}
#define SWFRM_ENGINE_TICK(p) ((void)swfrm_host_tick((p),eng_update,&swfrm_engine_observer))
'''
    main = 'int main(int argc, char **argv)\n{'
    if text.count(anchor) != 1 or text.count(main) != 1 or text.count('eng_update(&st);') != 3:
        raise ValueError('unsupported main.c revision; refusing to apply unverified patch')
    text = text.replace(anchor, body, 1)
    text = text.replace('eng_update(&st);', 'SWFRM_ENGINE_TICK(&st);')
    text = text.replace(main, main + '''
    if (getenv("SWFRM_OBSERVER_TRACE")) {
        swfrm_host_attach(&swfrm_engine_observer, NULL, NULL, 1);
        atexit(swfrm_observer_report);
    }''', 1)
    return text


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--golden-native', type=Path, required=True)
    parser.add_argument('--output-native', type=Path, required=True)
    args = parser.parse_args()
    src = args.golden_native.resolve()
    dst = args.output_native.resolve()
    if src == dst or src in dst.parents or dst in src.parents:
        parser.error('source and destination may not overlap')
    if dst.exists():
        parser.error('destination exists; refusing overwrite')
    main_file = src / 'src' / 'main.c'
    if not main_file.is_file() or not (src / 'src' / 'engine.h').is_file():
        parser.error('expected native/src/main.c and native/src/engine.h')
    patched = patch_main(main_file.read_text())
    shutil.copytree(src, dst, symlinks=True)
    (dst / 'src' / 'main.c').write_text(patched)
    for name in ('swfrm_host_tick.c', 'swfrm_host_tick.h'):
        shutil.copy2(Path(__file__).with_name(name), dst / 'src' / name)
    print(f'CP495 native observer installed into isolated copy: {dst}')
    print('Opt-in: SWFRM_OBSERVER_TRACE=1 ./wfengine --selftest --frames 1200')

if __name__ == '__main__':
    main()
