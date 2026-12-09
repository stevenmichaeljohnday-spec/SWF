#include <assert.h>
#include <stdio.h>
#include "../wargames/wargames_geometry.h"
int main(void){
 wg_arena g;wg_actor a,b;wg_init_arena(&g);
 assert(g.inner_right-g.inner_left==8);
 wg_place(&a,0,525,342);assert(wg_try_climb(&a,&g,1));
 for(int j=0;j<g.climb_frames;j++)wg_tick(&a,&g);
 assert(a.ring==1&&!a.transit);
 assert(wg_try_climb(&a,&g,0));
 for(int j=0;j<g.climb_frames;j++)wg_tick(&a,&g);
 assert(a.ring==0&&!a.transit);
 wg_place(&a,0,535,365);assert(wg_try_impact(&a,&g,1,WG_BACKDROP));
 for(int j=0;j<g.airborne_frames;j++)wg_tick(&a,&g);
 assert(a.ring==1&&!a.transit);
 wg_place(&a,1,598,350);assert(wg_try_impact(&a,&g,0,WG_CLOTHESLINE));
 for(int j=0;j<g.airborne_frames;j++)wg_tick(&a,&g);
 assert(a.ring==0);
 wg_place(&a,0,535,350);assert(wg_try_impact(&a,&g,1,WG_SLAM));
 for(int j=0;j<g.airborne_frames;j++)wg_tick(&a,&g);
 assert(a.ring==1);
 wg_place(&a,0,320,350);assert(!wg_try_climb(&a,&g,1));
 assert(!wg_try_impact(&a,&g,1,WG_BACKDROP));
 wg_place(&a,0,540,275);assert(!wg_try_climb(&a,&g,1));
 wg_place(&a,0,540,345);assert(wg_try_climb(&a,&g,1));
 assert(!wg_try_climb(&a,&g,1));
 wg_place(&a,0,200,350);a.vx=65536*1000;wg_tick(&a,&g);
 assert(a.ring==0&&(a.x>>16)<g.inner_left);
 wg_place(&b,1,850,350);assert(!wg_same_side(&a,&b));
 wg_place(&b,0,450,350);assert(wg_same_side(&a,&b));
 puts("CP347 geometry kernel passed");return 0;
}
