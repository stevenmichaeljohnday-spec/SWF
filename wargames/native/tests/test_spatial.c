#include "wg_spatial.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define P(v) ((int32_t)(v)<<16)
static void bounds(int32_t lo[2],int32_t hi[2]){
    lo[0]=P(116);hi[0]=P(543);lo[1]=P(577);hi[1]=P(1022);
}
int main(void){
    int32_t lo[2],hi[2];bounds(lo,hi);
    wg_space_body a[12]={{0}};
    a[0]=(wg_space_body){P(420),P(350),1,0,2};
    a[1]=(wg_space_body){P(430),P(350),0,0,2};
    a[2]=(wg_space_body){P(423),P(350),-1,0,1};
    a[3]=(wg_space_body){P(600),P(350),-1,1,1};
    a[4]=(wg_space_body){P(424),P(350),-1,0,0};
    int32_t x0=a[0].x,x1=a[1].x,y0=a[0].y,y1=a[1].y;
    unsigned initial=wg_space_overlap(a,12);
    wg_space_stats r=wg_space_resolve(a,12,lo,hi,P(300),P(404));
    assert(wg_space_overlap(a,12)<initial);
    assert(r.moved>0);assert(a[0].x==x0&&a[1].x==x1&&a[0].y==y0&&a[1].y==y1);
    assert(a[2].x!=P(423)||a[2].y!=P(350));
    assert(a[3].x==P(600)&&a[3].y==P(350));
    assert(a[4].x==P(424)&&a[4].y==P(350));
    /* In crowded corner, guard bounds. */
    a[5]=(wg_space_body){P(116),P(300),-1,0,1};
    a[6]=(wg_space_body){P(116),P(300),-1,0,1};
    (void)wg_space_resolve(a,12,lo,hi,P(300),P(404));
    for(int i=0;i<12;i++)if(a[i].mode){assert(a[i].x>=lo[a[i].ring]&&a[i].x<=hi[a[i].ring]);assert(a[i].y>=P(300)&&a[i].y<=P(404));}
    uint8_t team[12]={0,0,0,1,1,1};uint8_t selected[12]={0},occupied[12]={0};
    memset(a,0,sizeof(a));
    a[0]=(wg_space_body){P(300),P(350),-1,0,1};
    a[1]=(wg_space_body){P(303),P(351),-1,0,1};
    a[3]=(wg_space_body){P(310),P(350),-1,0,1};
    a[4]=(wg_space_body){P(314),P(350),-1,0,1};
    a[5]=(wg_space_body){P(300),P(350),-1,1,1};
    assert(wg_space_pick_target(a,team,12,0,selected,occupied)==3);
    selected[3]=2;assert(wg_space_pick_target(a,team,12,0,selected,occupied)==4);
    selected[3]=1;occupied[4]=1;assert(wg_space_pick_target(a,team,12,0,selected,occupied)==3);
    a[0].mode=0;assert(wg_space_pick_target(a,team,12,0,selected,occupied)==-1);
    puts("CP354: protected grapples, obstacle avoidance, bounds, per-ring and target congestion PASS");
    return 0;
}
