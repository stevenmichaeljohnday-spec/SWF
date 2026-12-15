#include "actor_moves.h"
#include "wf2012_native_bridge.h"
#include <assert.h>
#include <stdio.h>
/* ART-FREE TEST FIXTURES, not commercial source tables. */
const wf_move wf_2012_moves[95]={{.id=17}};
static const wf_move_group one[]={ {.status_id=0,.count=1,.attack_ids={17}} };
const actor_moves roster[38]={{44,one,1},{45,one,1}};
int main(void){
    wf2012_crosswalk ok={44,0,0,0,17,0x0A}, dup[]={ok,ok}, invalid=ok;
    assert(wf2012_bind_routes(NULL,0)==0);
    assert(wf2012_native_select(44,0,0x20)==0x20);
    assert(wf2012_bind_routes(&ok,1)==0);
    assert(wf2012_native_select(44,0,0x20)==0x0A);
    assert(wf2012_native_select(45,0,0x20)==0x20);
    assert(wf2012_native_select(2,0,0x20)==0x20);
    invalid.expected_donor_id=18;
    assert(wf2012_bind_routes(&invalid,1)==-3);
    assert(wf2012_native_select(44,0,0x20)==0x0A);
    assert(wf2012_bind_routes(dup,2)==-4);
    invalid=ok;invalid.native_move=0xFF;
    assert(wf2012_bind_routes(&invalid,1)==-2);
    invalid=ok;invalid.native_offset=63;
    assert(wf2012_bind_routes(&invalid,1)==-2);
    invalid=ok;invalid.native_slot=2;
    assert(wf2012_bind_routes(&invalid,1)==-2);
    assert(wf2012_bind_routes(NULL,0)==0);
    assert(wf2012_native_select(44,0,0x20)==0x20);
    puts("CP414_SYNTHETIC_BRIDGE_PASS");
    return 0;
}
