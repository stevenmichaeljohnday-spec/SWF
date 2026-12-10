#include "wg_crossring.h"
#include <stdlib.h>
int wg_crossring_eligible(const wg_arena *g,int ring,int x,int y,
                          uint16_t facing,int reach){
    if(!g||(ring!=WG_LEFT&&ring!=WG_RIGHT)||reach<0)return 0;
    if(y<g->transition_top||y>g->transition_bottom)return 0;
    int middle=ring==WG_LEFT?g->inner_left:g->inner_right;
    if(abs(x-middle)>reach)return 0;
    return ring==WG_LEFT?(facing&0x8000u)!=0:(facing&0x8000u)==0;
}
uint16_t wg_crossring_pose(int kind,unsigned tick,unsigned duration,int destination){
    unsigned p=kind==WG_CLIMB?(tick<duration/2?0x66u:0x67u):
                              (tick<duration/2?0x13u:0x12u);
    return (uint16_t)(p|(destination==WG_RIGHT?0x8000u:0));
}
