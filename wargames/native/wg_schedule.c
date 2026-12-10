#include "wg_schedule.h"
static const int slots[2][5]={{0,1,4,6,8},{2,3,5,7,9}};
int wg_team_slot(int team,int pos){return team>=0&&team<2&&pos>=0&&pos<5?slots[team][pos]:-1;}
int wg_entry_position(int slot){
    for(int t=0;t<2;t++)for(int i=0;i<5;i++)if(slots[t][i]==slot)return i;
    return -1;
}
int wg_arrival_slot(int position,int advantage_team){
    if(position<0||position>=10||advantage_team<0||advantage_team>1)return -1;
    if(position<2)return slots[position][0];
    int rank=1+(position-2)/2;
    int team=(position%2==0)?advantage_team:1-advantage_team;
    return slots[team][rank];
}
