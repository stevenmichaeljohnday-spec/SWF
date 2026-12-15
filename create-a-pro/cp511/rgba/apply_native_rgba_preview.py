#!/usr/bin/env python3
"""Reversibly stage a full-RGBA diagnostic compositor on top of CP511 audit.
Do not apply to the archived Golden Master or CP380. No gameplay/slot changes.
"""
import argparse
from pathlib import Path
import shutil
p=argparse.ArgumentParser()
p.add_argument('staged_native_root',type=Path)
a=p.parse_args()
root=Path(__file__).resolve().parent
src=a.staged_native_root/'src'
main=src/'main.c'
assert main.exists(),f'Native main.c absent: {main}'
s=main.read_text()
assert 'swf_factory_rgba.h' not in s, 'RGBA preview already patched'
def once(needle,replacement):
    global s
    assert s.count(needle)==1,(needle,s.count(needle))
    s=s.replace(needle,replacement,1)
once('#include "swf_factory_audit.h"','#include "swf_factory_audit.h"\n#include "swf_factory_rgba.h"')
once('    const char *wf_factory_directory = NULL;','    const char *wf_factory_directory = NULL;\n    const char *wf_factory_preview_dir = NULL, *wf_factory_preview_output = NULL;')
once('        else if (!strcmp(argv[i], "--roms")',
     '        else if (!strcmp(argv[i], "--factory-preview") && i + 2 < argc) { wf_factory_preview_dir = argv[++i]; wf_factory_preview_output = argv[++i]; headless = 1; }\n        else if (!strcmp(argv[i], "--roms")')
once('        if (shot && eng_render_shot(&st, shot) != 0)',
     '        if (wf_factory_preview_dir) {\n'
     '            static uint32_t factory_frame[512 * 384];\n'
     '            eng_render_frame(&st, factory_frame, 0);\n'
     '            return swf_factory_rgba_preview(wf_factory_preview_dir, wf_factory_preview_output,\n'
     '                factory_frame, (uint32_t)wf_view_w(), (uint32_t)wf_view_h());\n'
     '        }\n'
     '        if (shot && eng_render_shot(&st, shot) != 0)')
for f in ('swf_factory_rgba.c','swf_factory_rgba.h'):
    shutil.copy2(root/'src'/f,src/f)
main.write_text(s)
print('Staged native full-RGBA compositor. Original protected archives untouched.')
