#define _POSIX_C_SOURCE 200809L
#include "wf_native_pair_engine_adapter.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    eng_state st = {0};
    st.obj[0].active=1; st.obj[0].wrestler=12; st.obj[0].partner=1;
    st.obj[0].state=ST_MOVE; st.obj[0].move_id=0x52;
    st.obj[0].cue_flags=CF_SUB_HOLDER;
    st.obj[1].active=1; st.obj[1].wrestler=17; st.obj[1].partner=0;
    st.obj[1].state=ST_HELD; st.obj[1].cue_flags=CF_SUB_VICTIM;
    eng_state original = st;
    wf_native_pair_engine_reset();
    wf_native_pair_engine_tick(&st,0);
    assert(wf_native_pair_engine_starts()==0);
    assert(setenv("WF2012_LAB_ENABLE","1",1)==0);
    assert(setenv("WF_NATIVE_SUB_PROBE","1",1)==0);
    wf_native_pair_engine_tick(&st,1);
    assert(wf_native_pair_engine_starts()==0);
    wf_native_pair_engine_tick(&st,0);
    assert(wf_native_pair_engine_starts()==1);
    st.frame++;
    wf_native_pair_engine_tick(&st,0);
    assert(wf_native_pair_engine_starts()==1);
    st.obj[1].cue_flags=0;
    wf_native_pair_engine_tick(&st,0);
    assert(wf_native_pair_engine_ends()==1);
    st.frame=original.frame;
    st.obj[1].cue_flags=original.obj[1].cue_flags;
    assert(!memcmp(&st,&original,sizeof st));
    puts("PASS CP441 native eng_state adapter and opt-in/Rumble gates");
    return 0;
}
