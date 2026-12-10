#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "wg_spatial.h"
#define P(v) ((int32_t)(v)*65536)
int main(void){
    wg_space_body b[12];memset(b,0,sizeof b);
    b[0]=(wg_space_body){P(400),P(348),-1,0,1};
    b[2]=(wg_space_body){P(418),P(348),-1,0,1};
    assert(wg_space_pair_clear(b,12,0,2));
    b[4]=(wg_space_body){P(410),P(350),-1,0,1};
    assert(!wg_space_pair_clear(b,12,0,2)); /* a free third wrestler */
    b[4].x=P(449);assert(wg_space_pair_clear(b,12,0,2));
    b[4]=(wg_space_body){P(435),P(355),-1,0,2};
    assert(!wg_space_pair_clear(b,12,0,2)); /* locked reaction */
    b[4].ring=1;assert(wg_space_pair_clear(b,12,0,2));
    b[4]=(wg_space_body){P(450),P(370),5,0,2};
    b[5]=(wg_space_body){P(455),P(370),4,0,2};
    assert(!wg_space_pair_clear(b,12,0,2)); /* nearby composite pair */
    b[4].x=P(520);b[5].x=P(525);
    assert(wg_space_pair_clear(b,12,0,2));
    b[2].ring=1;assert(!wg_space_pair_clear(b,12,0,2));
    b[2].ring=0;b[2].mode=0;assert(!wg_space_pair_clear(b,12,0,2));
    b[2].mode=1;b[0].partner=2;assert(!wg_space_pair_clear(b,12,0,2));
    b[0].partner=-1;assert(!wg_space_pair_clear(b,12,0,0));
    /* Prefer the clear defender over a closer but occupied tie-up. */
    memset(b,0,sizeof b);
    uint8_t team[12]={0},selected[12]={0},occupied[12]={0};
    team[3]=team[4]=1;
    b[0]=(wg_space_body){P(300),P(350),-1,0,1};
    b[3]=(wg_space_body){P(310),P(350),-1,0,1};
    b[4]=(wg_space_body){P(390),P(350),-1,0,1};
    b[5]=(wg_space_body){P(314),P(350),-1,0,2};
    assert(wg_space_pick_target(b,team,12,0,selected,occupied)==4);
    b[4].mode=0;assert(wg_space_pick_target(b,team,12,0,selected,occupied)==3);
    assert(wg_space_group_depth(300,400,0)==300);
    assert(wg_space_group_depth(300,400,1)==350);
    assert(wg_space_group_depth(400,300,1)==350);
    assert(wg_space_group_depth(349,350,1)==349);
    puts("CP355 pre-grapple admission and shared depth tests: PASS");
    return 0;
}
