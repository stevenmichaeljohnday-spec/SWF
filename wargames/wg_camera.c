/* CP357: WarGames-only stable combat camera; pure and deterministic. */
#include "wg_camera.h"
#include <stdint.h>
static int bound(int x,int low,int high){return x<low?low:x>high?high:x;}
wg_camera_focus wg_camera_choose(const wg_camera_actor *a,int n,
 int current,int view,int world,int max_step){
    wg_camera_focus result={bound(current,0,world>view?world-view:0),0,0,-1};
    if(!a||n<1||n>WG_CAMERA_CAP||view<1||world<view||max_step<0)return result;
    int activity[2]={0},active[2]={0},engaged[2]={0};
    int midpoint=world/2;
    int64_t accum[2]={0};
    for(int i=0;i<n;i++){
        if(!a[i].state||a[i].ring>1)continue;
        int ring=a[i].ring;
        int x=bound((int)(a[i].x/65536),0,world);
        int mutual=a[i].partner>=0&&a[i].partner<n&&
          a[a[i].partner].partner==i&&a[a[i].partner].state&&
          a[a[i].partner].team!=a[i].team&&a[a[i].partner].ring==ring;
        int weight=mutual?4:(a[i].state==2?2:1);
        /* One tie-up is worth more than a couple of idle wrestlers;
         * still account for the majority of live fighters. */
        activity[ring]+=weight;
        active[ring]++;
        if(mutual)engaged[ring]++;
        accum[ring]+=(int64_t)x*weight;
    }
    if(!active[0]&&!active[1])return result;
    int selected=activity[1]>activity[0]?1:0;
    if(!active[selected])selected=1-selected;
    /* If two rings have similar action, keep the currently visible one.
       This eliminates indecisive ring-switching during 5-v-5 combat. */
    int previous=current+view/2>=midpoint?1:0;
    if(active[previous]>=2&&activity[previous]+1>=activity[1-previous])selected=previous;
    int center=(int)(accum[selected]/activity[selected]);
    int want=bound(center-view/2,0,world-view);
    int newx=bound(want,result.target_x-max_step,result.target_x+max_step);
    result.target_x=bound(newx,0,world-view);
    result.active=active[selected];result.engaged=engaged[selected];result.chosen_ring=selected;
    return result;
}
