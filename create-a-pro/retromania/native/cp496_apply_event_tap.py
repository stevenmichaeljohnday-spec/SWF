#!/usr/bin/env python3
"""Install CP496 into an isolated copy of an already instrumented CP495 native tree."""
from pathlib import Path
import argparse
import shutil

def instrument(source):
    marker='#include "swfrm_host_tick.h"'
    if source.count(marker)!=1:
        raise ValueError("CP495 host include signature mismatch")
    source=source.replace(marker,marker+'''
/* CP496 opt-in actual native gameplay delta capture, never combat mutation. */
#include "swfrm_native_combat_tap.h"
static swfrm_native_tap swfrm_combat_tap;
static void swfrm_close_combat_tap(void) {
    if (swfrm_combat_tap.csv) {
        fprintf(stderr,"SWFRM_CP496_EVENTS frames=%llu events=%llu status=%d\\n",
            (unsigned long long)swfrm_combat_tap.frames,
            (unsigned long long)swfrm_combat_tap.changes,
            (int)swfrm_combat_tap.failed);
        swfrm_native_tap_close(&swfrm_combat_tap);
    }
}
''',1)
    signature='int main(int argc, char **argv)\n{'
    if source.count(signature)!=1:
        raise ValueError("Unknown native main signature")
    return source.replace(signature,signature+'''
    const char *swfrm_event_path=getenv("SWFRM_NATIVE_EVENTS");
    if (swfrm_event_path&&swfrm_event_path[0]) {
        if (swfrm_native_tap_open(&swfrm_combat_tap,swfrm_event_path)==SWFRM_TAP_OK) {
            swfrm_host_attach(&swfrm_engine_observer,
                swfrm_native_tap_observe,&swfrm_combat_tap,1);
            atexit(swfrm_close_combat_tap);
        } else {
            fprintf(stderr,"SWFRM_CP496_EVENTS: unable to record; native game unaffected\\n");
        }
    }
''',1)

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--cp495-native',type=Path,required=True)
    ap.add_argument('--output-native',type=Path,required=True)
    args=ap.parse_args()
    src=args.cp495_native.resolve();dst=args.output_native.resolve()
    if src==dst or src in dst.parents or dst in src.parents or dst.exists():
        ap.error('requires a fresh non-overlapping destination')
    main_file=src/'src'/'main.c'
    if not main_file.is_file() or not (src/'src'/'swfrm_host_tick.c').is_file():
        ap.error('expected CP495 native source')
    patched=instrument(main_file.read_text())
    shutil.copytree(src,dst,symlinks=True)
    (dst/'src'/'main.c').write_text(patched)
    for name in ('swfrm_native_combat_tap.c','swfrm_native_combat_tap.h'):
        shutil.copy2(Path(__file__).with_name(name),dst/'src'/name)
    print(f'CP496 installed only into isolated native copy: {dst}')

if __name__=='__main__':main()
