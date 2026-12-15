#!/usr/bin/env python3
"""Instrument upstream Genesis Plus GX core in a temporary clone to dump VDP memory.
No modifications to Super WrestleFest. Core source remains available upstream.
Capture is native-endian; use gx_memory_convert.py before original sprite rendering.
"""
import argparse
from pathlib import Path

HELPER = r'''
/* SWF Rage donor diagnostic: dump actual post-frame VDP state (read-only). */
static unsigned long swf_vdp_frame_counter = 0;
static void swf_vdp_dump_if_requested(void)
{
    const char *folder = getenv("RAGE_VDP_CAPTURE_DIR");
    const char *step_value = getenv("RAGE_VDP_INTERVAL");
    const char *first_value = getenv("RAGE_VDP_FIRST_FRAME");
    unsigned long interval = step_value ? strtoul(step_value, NULL, 10) : 60ul;
    unsigned long first = first_value ? strtoul(first_value, NULL, 10) : 0ul;
    char prefix[1024], target[1100];
    FILE *f;
    swf_vdp_frame_counter++;
    if (!folder || !folder[0] || interval == 0 || swf_vdp_frame_counter < first)
        return;
    if ((swf_vdp_frame_counter - first) % interval)
        return;
    if (snprintf(prefix, sizeof(prefix), "%s/frame_%08lu", folder,
                 swf_vdp_frame_counter) >= (int)sizeof(prefix))
        return;
#define SWF_SAVE_BLOCK(ext, source, byte_count) do { \
    snprintf(target, sizeof(target), "%s.%s", prefix, ext); \
    f = fopen(target, "wb"); \
    if (f) { (void)fwrite(source, 1, byte_count, f); (void)fclose(f); } \
} while (0)
    SWF_SAVE_BLOCK("vram-native", vram, sizeof(vram));
    SWF_SAVE_BLOCK("cram-native", cram, sizeof(cram));
    SWF_SAVE_BLOCK("sat-native", sat, sizeof(sat));
    SWF_SAVE_BLOCK("reg", reg, sizeof(reg));
#undef SWF_SAVE_BLOCK
    snprintf(target, sizeof(target), "%s.meta.json", prefix);
    f = fopen(target, "wb");
    if (f) {
        fprintf(f, "{\"frame\":%lu,\"satb\":%u,\"reg5\":%u,"
                   "\"vwidth\":%d,\"vheight\":%d,"
                   "\"source\":\"genesis-plus-gx native little-endian VDP\"}\n",
                   swf_vdp_frame_counter, (unsigned)satb, (unsigned)reg[5],
                   vwidth, vheight);
        fclose(f);
    }
}
'''

def instrument(source):
    if "swf_vdp_dump_if_requested" in source:
        raise ValueError("Already instrumented")
    anchor="void retro_run(void)"
    if source.count(anchor)!=1:raise ValueError("Unexpected retro_run symbol count")
    source=source.replace("#include <stdio.h>","#include <stdio.h>\n#include <stdlib.h>",1)
    source=source.replace(anchor,HELPER+"\n"+anchor,1)
    start=source.index(anchor)
    dispatch="      system_frame_sms(do_skip);\n   }\n"
    if dispatch not in source[start:]:
        raise ValueError("Upstream full-frame dispatch changed; patch not applied")
    at=source.index(dispatch,start)+len(dispatch)
    return source[:at]+"\n   swf_vdp_dump_if_requested();\n"+source[at:]

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--file",type=Path,required=True)
    a=p.parse_args()
    a.file.write_text(instrument(a.file.read_text()))
    print("Instrumented upstream core for actual native VRAM/CRAM/SAT/reg frame dumps")
if __name__=="__main__":main()
