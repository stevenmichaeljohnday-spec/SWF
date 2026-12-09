#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../wargames/wg_team_policy.h"
#define PX(x) ((int32_t)(x)*65536)
int main(void){
    wg_combatant a[WG_TEAM_SLOTS];memset(a,0,sizeof a);
    for(int i=0;i<10;i++){
        a[i].active=1;a[i].team=(uint8_t)(i%2);
        a[i].ring=(uint8_t)(i/6);a[i].x=PX(100+i*10);a[i].y=PX(340);
    }
    assert(wg_choose_opponent(a,10,0)==1);
    assert(!wg_can_fight(&a[0],&a[2]));
    assert(!wg_can_fight(&a[0],&a[7]));
    a[1].queued=1;assert(wg_choose_opponent(a,10,0)==3);
    a[1].queued=0;a[1].transferring=1;assert(wg_choose_opponent(a,10,0)==3);
    a[1].transferring=0;a[1].active=0;assert(wg_choose_opponent(a,10,0)==3);
    a[3].eliminated=1;a[5].apron=1;assert(wg_choose_opponent(a,10,0)==-1);
    a[3].eliminated=0;a[3].ring=1;assert(wg_choose_opponent(a,10,0)==-1);
    a[3].ring=0;assert(wg_choose_opponent(a,10,0)==3);
    a[0].transferring=1;assert(!wg_can_fight(&a[0],&a[3]));
    a[0].transferring=0;
    assert(wg_choose_opponent(a,WG_TEAM_SLOTS,12)==-1);
    assert(wg_choose_opponent(a,WG_TEAM_SLOTS,-1)==-1);
    puts("CP349 5v5 team policy and target selection: PASS");
    return 0;
}
