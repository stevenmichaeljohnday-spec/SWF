#include "wg_link_guard.h"
#include <stddef.h>
#include <limits.h>
int wg_link_guard_probe(const wg_link_body *b,int n,
                         wg_link_observation *history,
                         unsigned threshold_frames,
                         unsigned max_dx,unsigned max_dy){
    if(!b||!history||n<2||n>64||!threshold_frames||!max_dx||!max_dy)return -1;
    int found=-1;
    for(int i=0;i<n;i++){
        int j=b[i].partner;
        int incompatible=j<=i||j>=n||!b[i].active||!b[j].active||
              b[j].partner!=i||!(b[i].held||b[j].held);
        if(incompatible){history[i].pair=-1;history[i].frames=0;continue;}
        int64_t dx=((int64_t)b[i].x-b[j].x)/65536;
        int64_t dy=((int64_t)b[i].y-b[j].y)/65536;
        if(dx<0)dx=-dx;if(dy<0)dy=-dy;
        /* Opposite rings are intrinsically incompatible after transition.
         * Large same-ring separation is also impossible for a frozen hold. */
        if(b[i].ring==b[j].ring&&dx<=(int64_t)max_dx&&dy<=(int64_t)max_dy){
            history[i].pair=-1;history[i].frames=0;continue;
        }
        if(history[i].pair!=j){history[i].pair=(int16_t)j;history[i].frames=1;}
        else if(history[i].frames<UINT16_MAX)history[i].frames++;
        if(history[i].frames>=threshold_frames&&found<0)found=i;
    }
    return found;
}
