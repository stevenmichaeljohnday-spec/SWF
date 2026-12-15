#include "swfrm_native_combat_tap.h"
#include "swfrm_host_tick.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define NEED(x) do{if(!(x)){fprintf(stderr,"CP496 FAIL line %d: %s\n",__LINE__,#x);return 1;}}while(0)
static void tick(eng_state *s){s->frame++;s->obj[0].state++;s->obj[2].hp-=5;}
int main(int argc,char **argv){
 NEED(argc==2);
 eng_state b={0},a={0};
 b.frame=5;b.obj[0].active=1;b.obj[0].wrestler=3;b.obj[0].state=1;
 b.obj[0].partner=-1;b.obj[0].opp=2;
 b.obj[2].active=1;b.obj[2].wrestler=9;b.obj[2].hp=100;
 a=b;a.frame=6;a.obj[0].state=5;a.obj[0].move_id=7;
 a.obj[0].partner=2;a.obj[2].hp=92;a.obj[2].dmg=4;
 a.obj[2].react_id=3;a.obj[2].pinning=1;
 swfrm_native_change_batch changes={0};
 NEED(swfrm_native_changes(&b,&a,&changes)==SWFRM_TAP_OK);
 NEED(changes.count==7);
 NEED(changes.changes[0].kind==SWFRM_NATIVE_STATE&&changes.changes[0].new_value==5);
 NEED(changes.changes[1].kind==SWFRM_NATIVE_MOVE&&changes.changes[1].new_value==7);
 NEED(changes.changes[3].kind==SWFRM_NATIVE_REACTION&&changes.changes[3].slot==2);
 NEED(changes.changes[4].kind==SWFRM_NATIVE_HEALTH&&changes.changes[4].old_value==100&&changes.changes[4].new_value==92);
 NEED(changes.changes[4].opponent_slot==0);
 swfrm_native_change_batch untouched={.count=17,.frame=123};
 NEED(swfrm_native_changes(&a,&b,&untouched)==SWFRM_TAP_INVALID);
 NEED(untouched.count==17&&untouched.frame==123);
 NEED(swfrm_native_changes(NULL,&a,&untouched)==SWFRM_TAP_INVALID);
 swfrm_native_tap t={0};
 NEED(swfrm_native_tap_open(&t,argv[1])==SWFRM_TAP_OK);
 NEED(swfrm_native_tap_observe(&b,&a,&t)==SWFRM_TAP_OK);
 NEED(t.frames==1&&t.changes==7&&t.kind_counts[SWFRM_NATIVE_HEALTH]==1);
 NEED(swfrm_native_tap_close(&t)==SWFRM_TAP_OK);
 eng_state live=b;swfrm_host_hook h={0};
 NEED(swfrm_host_attach(&h,NULL,NULL,1)==SWFRM_HOST_OK);
 NEED(swfrm_host_tick(&live,tick,&h)==SWFRM_HOST_OK);
 NEED(live.frame==6&&live.obj[2].hp==95);
 NEED(h.engine_ticks==1&&h.accepted==1&&h.refused==0);
 puts("CP496 PASS atomic native event extraction, CSV and opt-in engine-step compatibility");
 return 0;
}
