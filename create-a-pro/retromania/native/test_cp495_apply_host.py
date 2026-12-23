import tempfile
from pathlib import Path
from cp495_apply_host import patch_main
sample='''#include "keymap.h"
int main(int argc, char **argv)
{
eng_update(&st); eng_update(&st); eng_update(&st);
return 0;
}
'''
patched=patch_main(sample)
assert patched.count('SWFRM_ENGINE_TICK(&st);')==3
assert patched.count('SWFRM_OBSERVER_TRACE')==1
assert 'eng_update' in patched
try:
    patch_main(patched)
except ValueError:
    pass
else:
    raise AssertionError('double-application accepted')
for bad in ['#include "other.h"', '#include "keymap.h"\nint main(int argc, char **argv)\n{\neng_update(&st);\n}']:
    try:
        patch_main(bad)
    except ValueError:
        pass
    else:
        raise AssertionError('unmatched native source accepted')
print('CP495 PASS isolated Golden Master patch anchors, opt-in switch, refusal on unknown revisions')
