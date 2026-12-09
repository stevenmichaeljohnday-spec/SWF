#include <assert.h>
#include <stdio.h>
#include "wg_engine_bridge.h"
int main(void){
    eng_state st={0};wg_engine_bridge b;
    wg_bridge_init(&b);
    assert(wg_bridge_bind(&b,&st,0,0,520,340,0));
    assert(wg_bridge_bind(&b,&st,1,1,615,350,1));
    assert(wg_bridge_is_foe(&b,0,1));
    assert(!wg_bridge_is_foe(&b,0,0));
    assert(st.obj[0].x==(520<<16)&&st.obj[0].active);
    assert(!wg_bridge_climb(&b,&st,1,1));
    wg_bridge_walk(&b,&st,0,1,3<<16);
    for(int i=0;i<100;i++)wg_bridge_step(&b,&st);
    assert(b.body[0].ring==WG_LEFT);
    assert((st.obj[0].x>>16)<=b.arena.inner_left-13);
    assert(wg_bridge_climb(&b,&st,0,WG_RIGHT));
    assert(!wg_bridge_climb(&b,&st,0,WG_RIGHT));
    for(int i=0;i<b.arena.climb_frames;i++)wg_bridge_step(&b,&st);
    assert(b.body[0].ring==WG_RIGHT && st.obj[0].x==b.body[0].x);
    for(int i=0;i<10;i++)wg_bridge_step(&b,&st);
    assert(wg_bridge_climb(&b,&st,0,WG_LEFT));
    for(int i=0;i<b.arena.climb_frames;i++)wg_bridge_step(&b,&st);
    assert(b.body[0].ring==WG_LEFT);
    for(int i=0;i<10;i++)wg_bridge_step(&b,&st);
    assert(wg_bridge_throw(&b,&st,0,WG_RIGHT,WG_BACKDROP));
    for(int i=0;i<b.arena.airborne_frames;i++)wg_bridge_step(&b,&st);
    assert(b.body[0].ring==WG_RIGHT);
    assert(!wg_bridge_bind(&b,&st,-1,0,0,0,0));
    assert(!wg_bridge_bind(&b,&st,12,0,0,0,0));
    assert(!wg_bridge_bind(&b,&st,2,3,0,0,0));
    assert(!wg_bridge_bind(&b,&st,2,0,0,0,3));
    puts("CP349 engine-struct adapter regression: PASS");
    return 0;
}
