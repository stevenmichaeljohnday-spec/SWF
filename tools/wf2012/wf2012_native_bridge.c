#include "wf2012_native_bridge.h"
#include "actor_moves.h"
#include "wf2012_lab_routes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern const actor_moves roster[38];
extern const wf_move wf_2012_moves[95];
static wf2012_crosswalk route_bank[38u*63u];
static size_t nroutes;
static uint8_t reported[76][63];

static int is_actor(unsigned slot) {
    for (size_t i=0;i<38;i++) if(roster[i].slot==slot) return 1;
    return 0;
}
int wf2012_bind_routes(const wf2012_crosswalk *routes, size_t count) {
    if(count > sizeof route_bank/sizeof route_bank[0] || (count && !routes)) return -1;
    /* All-or-nothing verification: neither invalid duplicates nor unknown
     * source IDs can poison the active mapping. */
    for (size_t i=0;i<count;i++) {
        const wf2012_crosswalk *r=&routes[i];
        if (r->native_slot<12 || r->native_slot>=76 || !is_actor(r->native_slot) ||
            r->native_offset>=63 || r->donor_status>8 || r->donor_ordinal>3 ||
            r->native_move==0xFFu) return -2;
        wf_move_candidate c;
        if(actor_candidate(roster,38,wf_2012_moves,95,r->native_slot,
                           r->donor_status,r->donor_ordinal,&c)!=WF_MOVE_OK ||
           !c.move || c.move->id != r->expected_donor_id) return -3;
        for(size_t j=0;j<i;j++)if(routes[j].native_slot==r->native_slot &&
                                 routes[j].native_offset==r->native_offset) return -4;
    }
    if(count) memcpy(route_bank,routes,count*sizeof *routes);
    nroutes=count;
    memset(reported,0,sizeof reported);
    return 0;
}
unsigned wf2012_native_select(unsigned slot,unsigned off,unsigned fallback) {
    (void)wf2012_lab_init();
    if(slot>=76 || off>=63 || !is_actor(slot)) return fallback;
    for(size_t i=0;i<nroutes;i++) {
        const wf2012_crosswalk *r=&route_bank[i];
        if(r->native_slot!=slot || r->native_offset!=off)continue;
        if(getenv("WF2012_PROBE") && !reported[slot][off]){
            fprintf(stderr,"WF2012_ROUTE slot=%u native_offset=%u donor_status=%u donor_ordinal=%u donor_move=%d native_move=%u\n",
                    slot,off,r->donor_status,r->donor_ordinal,r->expected_donor_id,r->native_move);
            reported[slot][off]=1;
        }
        return r->native_move;
    }
    if(getenv("WF2012_PROBE") && !reported[slot][off]){
        fprintf(stderr,"WF2012_UNMAPPED slot=%u native_offset=%u stock_move=%u\n",slot,off,fallback);
        reported[slot][off]=1;
    }
    return fallback;
}
