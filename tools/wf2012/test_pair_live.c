#define _POSIX_C_SOURCE 200809L
#include "wf2012_pair_live.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int rumble;
int eng_rumble_armed(void){return rumble;}
int main(void){
    eng_state st;
    memset(&st,0,sizeof st);
    st.obj[0].active=1;st.obj[0].wrestler=45;
    st.obj[0].state=ST_MOVE;st.obj[0].move_id=0x2c;
    st.obj[0].partner=2;st.obj[0].count=8;st.obj[0].frame=0;
    st.obj[2].active=1;st.obj[2].wrestler=71;
    st.obj[2].state=ST_HELD;st.obj[2].partner=0;st.obj[2].spr=0xffffu;
    st.frame=35;
    unsigned pose=0;int anchor=-1,dx=-99;
    assert(setenv("WF2012_LAB_ENABLE","1",1)==0);
    assert(setenv("WF2012_PAIR_LIVE","backbreaker",1)==0);
    wf2012_pair_live_reset();wf2012_pair_live_observe(&st);
    assert(wf2012_pair_live_pose(&st,0,&pose,&anchor,&dx));
    assert(pose==640&&anchor==0&&dx==0);
    assert(wf2012_pair_live_pose(&st,2,&pose,&anchor,&dx));
    assert(pose==647&&anchor==0&&dx==25);
    assert(st.obj[2].spr==0xffffu);
    st.frame=75;st.obj[0].frame=3;st.obj[0].count=11;
    assert(wf2012_pair_live_pose(&st,0,&pose,&anchor,&dx));
    assert(pose>=640&&pose<=646);
    st.obj[2].state=ST_REACT;
    assert(!wf2012_pair_live_pose(&st,2,&pose,&anchor,&dx));
    assert(wf2012_pair_live_pose(&st,0,&pose,&anchor,&dx));
    st.obj[0].move_id=0x31;
    wf2012_pair_live_observe(&st);
    assert(!wf2012_pair_live_pose(&st,0,&pose,&anchor,&dx));
    st.obj[0].move_id=0x2c;st.obj[2].state=ST_HELD;
    st.frame=80;rumble=1;
    wf2012_pair_live_observe(&st);
    assert(!wf2012_pair_live_pose(&st,0,&pose,&anchor,&dx));
    rumble=0;st.obj[0].partner=2;
    unsetenv("WF2012_LAB_ENABLE");
    wf2012_pair_live_reset();wf2012_pair_live_observe(&st);
    assert(!wf2012_pair_live_pose(&st,0,&pose,&anchor,&dx));
    setenv("WF2012_LAB_ENABLE","1",1);
    st.obj[0].wrestler=44;
    wf2012_pair_live_reset();wf2012_pair_live_observe(&st);
    assert(!wf2012_pair_live_pose(&st,0,&pose,&anchor,&dx));
    puts("CP418_ACTION_DRIVEN_PAIRED_NATIVE_FRAME_PASS");
    return 0;
}
