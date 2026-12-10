#include "wg_spread.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define P(v) ((int32_t)((v)*65536))
static void limits(int32_t left[2],int32_t right[2]){
    left[0]=P(116);right[0]=P(543);
    left[1]=P(577);right[1]=P(1022);
}
int main(void){
    int32_t lo[2],hi[2];limits(lo,hi);
    wg_space_body b[12]={{0}};
    b[0]=(wg_space_body){P(402),P(348),1,0,2};
    b[1]=(wg_space_body){P(426),P(348),0,0,2};
    b[2]=(wg_space_body){P(412),P(351),-1,0,1};
    b[3]=(wg_space_body){P(413),P(350),-1,0,1};
    b[4]=(wg_space_body){P(911),P(351),-1,1,1};
    b[5]=(wg_space_body){P(700),P(349),-1,1,1};
    uint64_t start=wg_spread_congestion(b,12);
    wg_space_body locked0=b[0],locked1=b[1],cross=b[4];
    wg_spread_stats r=wg_spread_resolve(b,12,lo,hi,P(300),P(400));
    assert(r.initial==start && r.final<=r.initial && r.moves>0);
    assert(r.final==wg_spread_congestion(b,12));
    assert(memcmp(&b[0],&locked0,sizeof locked0)==0);
    assert(memcmp(&b[1],&locked1,sizeof locked1)==0);
    /* Ring-1 actor is isolated from ring-0 crowd. */
    assert(memcmp(&b[4],&cross,sizeof cross)==0);
    for(int i=0;i<12;i++)if(b[i].mode){
        assert(b[i].x>=lo[b[i].ring]&&b[i].x<=hi[b[i].ring]);
        assert(b[i].y>=P(300)&&b[i].y<=P(400));
    }
    assert((b[2].x-P(412))<=P(6)&&(b[2].x-P(412))>=-P(6));
    assert((b[3].y-P(350))<=P(6)&&(b[3].y-P(350))>=-P(6));
    /* Two identical runs must be deterministic. */
    wg_space_body copy[12]={{0}};
    copy[0]=locked0;copy[1]=locked1;
    copy[2]=(wg_space_body){P(412),P(351),-1,0,1};
    copy[3]=(wg_space_body){P(413),P(350),-1,0,1};
    copy[4]=cross;copy[5]=(wg_space_body){P(700),P(349),-1,1,1};
    wg_spread_stats r2=wg_spread_resolve(copy,12,lo,hi,P(300),P(400));
    assert(r.final==r2.final&&memcmp(copy,b,sizeof b)==0);
    /* A pile of 10 in one ring is monotone over repeated frames. */
    memset(copy,0,sizeof copy);
    for(int i=0;i<10;i++)copy[i]=(wg_space_body){P(420+i%3),P(350+i%2),-1,0,1};
    uint64_t crowded=wg_spread_congestion(copy,12);
    for(int i=0;i<20;i++){
        wg_spread_stats s=wg_spread_resolve(copy,12,lo,hi,P(300),P(400));
        assert(s.final<=s.initial);
    }
    assert(wg_spread_congestion(copy,12)<crowded);
    assert(wg_spread_resolve(NULL,12,lo,hi,P(300),P(400)).moves==0);
    assert(wg_spread_resolve(copy,13,lo,hi,P(300),P(400)).moves==0);
    puts("CP358: deterministic free-actor spacing, coupled-move protection, multi-ring bounds, monotone crowd objective PASS");
}
