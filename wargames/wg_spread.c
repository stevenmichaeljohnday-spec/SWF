/* CP358: deterministic WarGames-only iterative congestion solver.
 * The CP354 solver remains default to preserve existing replay evidence.
 * All motion is bounded, legal, and applied only to freely walking bodies.
 */
#include "wg_spread.h"
#include <stdint.h>
#include <string.h>

int wg_spread_due(int64_t frame,int period){
    return frame>=0&&period>=1&&period<=120&&frame%period==0;
}

static int near_penalty(int64_t dx,int64_t dy,int radius_x,int radius_y){
    int64_t ax=dx<0?-dx:dx, ay=dy<0?-dy:dy;
    if(ax>=radius_x||ay>=radius_y)return 0;
    return (int)((radius_x-ax)*(radius_y-ay));
}
static int valid(const wg_space_body *b){return b->mode!=0&&b->ring<=1;}
static int linked(const wg_space_body *b,int i,int j){
    return i!=j&&b[i].partner==j&&b[j].partner==i&&
           valid(&b[i])&&valid(&b[j])&&b[i].ring==b[j].ring;
}
/* Normal foot-overlap + the *composite* envelope of a coupled ROM grapple.
 * Calculate each linked envelope once; no duplicate force against both feet.
 * The objective is diagnostic and deliberately independent of slot ordering. */
uint64_t wg_spread_congestion(const wg_space_body *b,int n){
    if(!b||n<1||n>WG_SPACE_CAP)return 0;
    uint64_t score=0;
    for(int i=0;i<n;i++)if(valid(&b[i])){
        for(int j=i+1;j<n;j++)if(valid(&b[j])&&b[i].ring==b[j].ring&&
            !linked(b,i,j)){
            int64_t dx=((int64_t)b[i].x-b[j].x)/65536;
            int64_t dy=((int64_t)b[i].y-b[j].y)/65536;
            score+=(uint64_t)near_penalty(dx,dy,26,15);
        }
    }
    for(int i=0;i<n;i++)if(valid(&b[i])&&b[i].partner>i&&
         b[i].partner<n&&linked(b,i,b[i].partner)){
        int partner=b[i].partner;
        int64_t mx=((int64_t)b[i].x+b[partner].x)/2;
        int64_t my=((int64_t)b[i].y+b[partner].y)/2;
        for(int k=0;k<n;k++)if(k!=i&&k!=partner&&valid(&b[k])&&
             b[k].ring==b[i].ring){
            int64_t dx=((int64_t)b[k].x-mx)/65536;
            int64_t dy=((int64_t)b[k].y-my)/65536;
            /* Free walkers should clear a linked throw. Locked third-party
             * sprites cannot move, but their conflict remains measurable. */
            score+=(uint64_t)near_penalty(dx,dy,42,23);
        }
    }
    return score;
}
static int32_t clamp(int64_t x,int32_t lo,int32_t hi){
    if(x<lo)return lo;if(x>hi)return hi;return (int32_t)x;
}
/* Try local alternatives rather than moving the first eligible slot and
 * reverting the entire crowd when a later pair collides. This eliminates
 * unrelated global rollback while ensuring no trial worsens congestion. */
wg_spread_stats wg_spread_resolve(wg_space_body *b,int n,
    const int32_t left[2],const int32_t right[2],int32_t top,int32_t bottom){
    wg_spread_stats result={0};
    if(!b||!left||!right||n<1||n>WG_SPACE_CAP||top>bottom)return result;
    for(int r=0;r<2;r++)if(left[r]>right[r])return result;
    result.initial=wg_spread_congestion(b,n);
    uint64_t current=result.initial;
    /* Max 2 iterations * 3 px / iteration = 6 px per wrestler per frame. */
    for(int pass=0;pass<2;pass++)for(int i=0;i<n;i++){
        if(b[i].mode!=1||b[i].ring>1)continue;
        wg_space_body save=b[i],winner=save;
        uint64_t best=current;
        int ring=b[i].ring;
        /* A 3-pixel step offers maximum escape from dense clusters; the
         * one-pixel alternatives avoid overshoot near adjacent bodies. */
        const int step[4]={3,-3,1,-1};
        for(int axis=0;axis<2;axis++)for(int k=0;k<4;k++){
            b[i]=save;
            if(!axis)b[i].x=clamp((int64_t)save.x+(int64_t)step[k]*65536,
                left[ring],right[ring]);
            else b[i].y=clamp((int64_t)save.y+(int64_t)step[k]*65536,
                top,bottom);
            if(b[i].x==save.x&&b[i].y==save.y)continue;
            result.trials++;
            uint64_t trial=wg_spread_congestion(b,n);
            if(trial<best){best=trial;winner=b[i];}
        }
        b[i]=winner;
        if(best<current){current=best;result.moves++;}
    }
    result.final=current;
    return result;
}
