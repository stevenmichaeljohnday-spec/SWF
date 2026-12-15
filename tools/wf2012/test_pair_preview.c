#include "wf2012_pair_preview.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(void){
    unsigned pose=0;int dx=0;
    assert(wf2012_pair_victim_index(-1)==-1);
    assert(wf2012_pair_victim_index(0)==0);
    assert(wf2012_pair_victim_index(7)==6);
    assert(wf2012_pair_victim_index(13)==11);
    assert(wf2012_pair_victim_index(14)==-1);
    unsetenv("WF2012_PAIR_PREVIEW");
    assert(!wf2012_pair_preview_pose(45,60,&pose,&dx));
    assert(setenv("WF2012_PAIR_PREVIEW","backbreaker",1)==0);
    assert(setenv("WF2012_PAIR_BEGIN","60",1)==0);
    assert(wf2012_pair_preview_pose(45,60,&pose,&dx)&&pose==640&&dx==0);
    assert(wf2012_pair_preview_pose(71,60,&pose,&dx)&&pose==647&&dx==25);
    assert(wf2012_pair_preview_pose(45,67,&pose,&dx)&&pose==643);
    assert(wf2012_pair_preview_pose(71,67,&pose,&dx)&&pose==650);
    assert(wf2012_pair_preview_pose(45,73,&pose,&dx)&&pose==646);
    assert(wf2012_pair_preview_pose(71,73,&pose,&dx)&&pose==652);
    assert(!wf2012_pair_preview_pose(45,74,&pose,&dx));
    /* 44 Randy Savage's source Backbreaker attacker track is none_sprite. */
    assert(setenv("WF2012_PAIR_ATTACKER","44",1)==0);
    assert(setenv("WF2012_PAIR_VICTIM","71",1)==0);
    assert(!wf2012_pair_preview_pose(44,67,&pose,&dx));
    assert(!wf2012_pair_preview_pose(71,67,&pose,&dx));
    /* The same Savage CAN be the victim of Jake's move. */
    assert(setenv("WF2012_PAIR_ATTACKER","45",1)==0);
    assert(setenv("WF2012_PAIR_VICTIM","44",1)==0);
    assert(wf2012_pair_preview_pose(44,67,&pose,&dx)&&pose==650);
    /* Mr Perfect DDT attacker and Jake recipient are both present. */
    assert(setenv("WF2012_PAIR_PREVIEW","ddt",1)==0);
    assert(setenv("WF2012_PAIR_ATTACKER","71",1)==0);
    assert(setenv("WF2012_PAIR_VICTIM","45",1)==0);
    assert(wf2012_pair_preview_pose(71,62,&pose,&dx)&&pose==654&&dx==0);
    assert(wf2012_pair_preview_pose(45,62,&pose,&dx)&&pose==660&&dx==12);
    puts("CP417_SOURCE_ROLE_AND_PAIRED_FRAME_PASS");
    return 0;
}
