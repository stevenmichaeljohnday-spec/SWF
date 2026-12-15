#!/usr/bin/env python3
"""Apply to disposable *already CP511-RGBA-staged* native copy only."""
import argparse, pathlib, shutil
p=argparse.ArgumentParser();p.add_argument('native',type=pathlib.Path);a=p.parse_args()
src=a.native/'src';main=src/'main.c';s=main.read_text()
assert 'swf_factory_rgba.h' in s and 'swf_factory_actor.h' not in s

def replace(old,new):
    global s
    assert s.count(old)==1,(old,s.count(old))
    s=s.replace(old,new,1)
replace('#include "swf_factory_rgba.h"','#include "swf_factory_rgba.h"\n#include "swf_factory_actor.h"\n#include "swf_factory_moveset.h"')
replace('    const char *wf_factory_preview_dir = NULL, *wf_factory_preview_output = NULL;',
        '    const char *wf_factory_preview_dir = NULL, *wf_factory_preview_output = NULL;\n'
        '    const char *wf_actor_dir = NULL, *wf_actor_out = NULL; long wf_actor_every = 0;')
replace('        else if (!strcmp(argv[i], "--roms")',
        '        else if (!strcmp(argv[i], "--factory-actor-sequence") && i + 3 < argc) {\n'
        '            wf_actor_dir=argv[++i]; wf_actor_out=argv[++i]; wf_actor_every=atol(argv[++i]);\n'
        '            if(wf_actor_every<1 || wf_actor_every>10000) return 2; headless=1;\n'
        '        }\n        else if (!strcmp(argv[i], "--roms")')
replace('            trace_frame(&st, i);',
        '            trace_frame(&st, i);\n'
        '            if(wf_actor_dir && i == 0){\n'
        '                const swfm_profile *s=swfm_get_profile(SWFM_SAVAGE_2012);\n'
        '                const swfm_profile *b=swfm_get_profile(SWFM_BULLDOG_1992);\n'
        '                if(!swfm_valid(s)||!swfm_valid(b))return 2;\n'
        '                printf("FACTORY_MOVESET Savage_finisher=%s Bulldog_finisher=%s execution=NOT_WIRED\\n",swfm_finisher(s),swfm_finisher(b));\n'
        '            }\n'
        '            if(wf_actor_dir && i % wf_actor_every == 0){\n'
        '                static uint32_t actor_pixels[512 * 384]; char actor_path[1024];\n'
        '                int npath=snprintf(actor_path,sizeof actor_path,"%s/f%06ld.png",wf_actor_out,i);\n'
        '                if(npath<0||(size_t)npath>=sizeof actor_path)return 2;\n'
        '                eng_render_frame(&st,actor_pixels,0);\n'
        '                if(swf_factory_actor_capture(wf_actor_dir,actor_path,actor_pixels,\n'
        '                     (uint32_t)wf_view_w(),(uint32_t)wf_view_h(),&st))return 2;\n'
        '            }')
for filename in ('swf_factory_actor.c','swf_factory_actor.h','swf_factory_moveset.c','swf_factory_moveset.h'):
    shutil.copy2(pathlib.Path(__file__).parent/'src'/filename,src/filename)
main.write_text(s)
print('CP511 actor observer staged: no protected source touched.')
