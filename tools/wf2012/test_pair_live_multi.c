#define _POSIX_C_SOURCE 200809L
#include "wf2012_pair_live.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int rumble;
int eng_rumble_armed(void) { return rumble; }

static void pair(eng_state *st,int attacker,int recipient,int aw,int vw){
    st->obj[attacker].active=1;
    st->obj[attacker].wrestler=aw;
    st->obj[attacker].state=ST_MOVE;
    st->obj[attacker].move_id=0x2c;
    st->obj[attacker].partner=recipient;
    st->obj[attacker].count=8;
    st->obj[attacker].frame=0;
    st->obj[recipient].active=1;
    st->obj[recipient].wrestler=vw;
    st->obj[recipient].state=ST_HELD;
    st->obj[recipient].partner=attacker;
    st->obj[recipient].spr=0xffffu;
}
static int pose(const eng_state *st,int actor,unsigned *sprite,int *anchor,int *dx){
    return wf2012_pair_live_pose(st,actor,sprite,anchor,dx);
}
int main(void){
    eng_state st;
    memset(&st,0,sizeof st);
    assert(setenv("WF2012_LAB_ENABLE","1",1)==0);
    assert(setenv("WF2012_PAIR_LIVE","backbreaker",1)==0);
    st.frame=100;
    pair(&st,0,2,45,71);
    pair(&st,4,6,56,68);
    eng_state unchanged=st;
    unsigned sprite=0;
    int anchor=-1,dx=-1;

    wf2012_pair_live_reset();
    wf2012_pair_live_observe(&st);
    assert(!memcmp(&st,&unchanged,sizeof st));

    assert(pose(&st,0,&sprite,&anchor,&dx) && sprite==640 && anchor==0 && dx==0);
    assert(pose(&st,2,&sprite,&anchor,&dx) && sprite==647 && anchor==0 && dx==25);
    assert(pose(&st,4,&sprite,&anchor,&dx) && sprite==640 && anchor==4 && dx==0);
    assert(pose(&st,6,&sprite,&anchor,&dx) && sprite==647 && anchor==4 && dx==25);
    assert(!pose(&st,9,&sprite,&anchor,&dx));

    /* A third actor may not steal an already occupied recipient. */
    pair(&st,8,6,58,68);
    wf2012_pair_live_observe(&st);
    assert(!pose(&st,8,&sprite,&anchor,&dx));
    assert(pose(&st,4,&sprite,&anchor,&dx) && anchor==4);

    /* One pair's release must not stop another's art. */
    st.obj[0].move_id=0x31;
    st.frame=110;
    wf2012_pair_live_observe(&st);
    assert(!pose(&st,0,&sprite,&anchor,&dx));
    assert(!pose(&st,2,&sprite,&anchor,&dx));
    assert(pose(&st,4,&sprite,&anchor,&dx) && anchor==4);
    assert(pose(&st,6,&sprite,&anchor,&dx) && anchor==4);

    /* Changing the native attacker partner immediately invalidates the old pair.
       Its former recipient must not inherit any animation or anchor. */
    st.obj[8].move_id=0x31; /* contender has exited the move. */
    st.obj[4].partner=7;
    wf2012_pair_live_observe(&st);
    assert(!pose(&st,4,&sprite,&anchor,&dx));
    assert(!pose(&st,6,&sprite,&anchor,&dx));

    /* Re-establish two independent instances with the native move still active. */
    st.obj[4].partner=6;
    st.obj[0].move_id=0x2c;
    st.frame=120;
    wf2012_pair_live_observe(&st);
    assert(pose(&st,0,&sprite,&anchor,&dx));
    assert(pose(&st,4,&sprite,&anchor,&dx));

    /* Global lab opt-out and Royal Rumble exclusion clear ALL paired sessions. */
    rumble=1;
    wf2012_pair_live_observe(&st);
    assert(!pose(&st,0,&sprite,&anchor,&dx));
    assert(!pose(&st,4,&sprite,&anchor,&dx));
    rumble=0;
    wf2012_pair_live_observe(&st);
    assert(pose(&st,0,&sprite,&anchor,&dx));
    assert(pose(&st,4,&sprite,&anchor,&dx));
    assert(unsetenv("WF2012_LAB_ENABLE")==0);
    wf2012_pair_live_observe(&st);
    assert(!pose(&st,0,&sprite,&anchor,&dx));
    assert(!pose(&st,4,&sprite,&anchor,&dx));

    puts("CP432_MULTI_PAIR_NATIVE_ACTION_LAB_PASS");
    return 0;
}
