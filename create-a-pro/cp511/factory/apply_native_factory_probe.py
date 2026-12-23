#!/usr/bin/env python3
"""Add the factory audit to an *extracted, staged* Golden Master native tree.
Does not touch the source ZIP, CP380, the Royal Rumble path or gameplay events.
"""
import argparse
from pathlib import Path
import shutil
p=argparse.ArgumentParser();p.add_argument('staged_native_root',type=Path);a=p.parse_args()
root=Path(__file__).resolve().parent
src=a.staged_native_root/'src'
main=src/'main.c'
assert main.is_file(),f'missing {main}'
s=main.read_text()
assert '#include "swf_factory_audit.h"' not in s,'already patched'
def once(needle,replacement):
 global s
 assert s.count(needle)==1, f'exact native integration anchor absent/ambiguous: {needle}'
 s=s.replace(needle,replacement,1)
once('#include <SDL.h>','#include <SDL.h>\n#include "swf_factory_audit.h"')
once('    long frames = -1;', '    const char *wf_factory_directory = NULL;\n    long frames = -1;')
once('        if (!strcmp(argv[i], "--roms")', '        if (!strcmp(argv[i], "--factory-audit") && i + 1 < argc) { wf_factory_directory = argv[++i]; headless = 1; }\n        else if (!strcmp(argv[i], "--roms")')
once('    eng_state st;\n','    if (wf_factory_directory) return swf_factory_audit(wf_factory_directory);\n    eng_state st;\n')
for name in ('swf_factory_audit.c','swf_factory_audit.h'):
 shutil.copy2(root/'src'/name,src/name)
main.write_text(s)
print('Factory audit staged; no gameplay event or ROM source changed.')
