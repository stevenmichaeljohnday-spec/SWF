#include "actor_moves.h"
#include "wf2012_native_bridge.h"
#include "wf2012_lab_routes.h"
#include <assert.h>
#include <stdio.h>
const wf_move wf_2012_moves[95]={{.id=17}};
static const wf_move_group move_group[]={ {.status_id=1,.count=1,.attack_ids={17}} };
const actor_moves roster[38]={{44,move_group,1},{45,move_group,1}};
int main(void){
    int n=wf2012_lab_init();
    if(n>0){
        assert(n==1);
        assert(wf2012_native_select(44,30,99)==36);
        assert(wf2012_native_select(45,30,99)==99);
        puts("CP416_LAB_ACTIVE_PASS");
    }else{
        assert(wf2012_native_select(44,30,99)==99);
        puts("CP416_LAB_INACTIVE_OR_REJECTED_PASS");
    }
    return 0;
}
