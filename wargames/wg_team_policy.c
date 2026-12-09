#include "wg_team_policy.h"
int wg_can_fight(const wg_combatant *a, const wg_combatant *b){
    if(!a||!b||a==b)return 0;
    if(!a->active||!b->active||a->queued||b->queued||a->eliminated||b->eliminated)return 0;
    if(a->apron||b->apron||a->transferring||b->transferring)return 0;
    return a->team<=1&&b->team<=1&&a->team!=b->team&&a->ring==b->ring;
}
int wg_choose_opponent(const wg_combatant *all,int count,int self){
    if(!all||count<1||count>WG_TEAM_SLOTS||self<0||self>=count)return -1;
    int best=-1;uint64_t best_dist=0;
    for(int j=0;j<count;j++){
        if(j==self||!wg_can_fight(all+self,all+j))continue;
        int64_t dx=((int64_t)all[self].x-all[j].x)/65536;
        int64_t dy=((int64_t)all[self].y-all[j].y)/65536;
        uint64_t d=(uint64_t)(dx*dx+dy*dy);
        if(best<0||d<best_dist){best=j;best_dist=d;}
    }
    return best;
}
