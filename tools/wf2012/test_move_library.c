#include "wf_move_library.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 wf_move m[2]={{1,2,3,4,5,6,7,8},{2,3,4,5,6,7,8,9}};
 wf_move_group g[1]={{7,2,{2,1},{-2,4},{5,-6},{200,300}}};
 wf_move_candidate c;
 assert(wf_moves_validate(m,2,g,1)==WF_MOVE_OK);
 assert(wf_move_candidate_at(m,2,g,1,7,0,&c)==WF_MOVE_OK);
 assert(c.move==&m[1]&&c.move->id==2&&c.energy_mod==-2&&c.motion_mod==5&&c.score_source==200);
 assert(wf_move_candidate_at(m,2,g,1,7,1,&c)==WF_MOVE_OK&&c.move->id==1);
 assert(wf_move_candidate_at(m,2,g,1,7,2,&c)==WF_MOVE_INVALID);
 assert(wf_move_candidate_at(m,2,g,1,8,0,&c)==WF_MOVE_MISSING);
 g[0].attack_ids[1]=999;assert(wf_moves_validate(m,2,g,1)==WF_MOVE_INVALID);
 g[0].attack_ids[1]=1;m[1].id=1;assert(wf_moves_validate(m,2,g,1)==WF_MOVE_INVALID);
 puts("PASS source-neutral 2012 move library and selection validation");return 0;
}
