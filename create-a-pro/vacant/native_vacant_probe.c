/* CP391 native ROM routing audit. This does NOT prove gameplay visuals. */
#include "engine.h"
#include "../../create-a-pro/vacant/vacant.h"
#include "../../create-a-pro/runtime/cap0_runtime.h"
#include <stdio.h>
int swf_cap0_vacant_probe(void) {
    cap0_vacant_recipe recipe,clone;
    cap0_vacant_audit report;
    cap0_runtime runtime;
    cap0_rt_binding slots[101];
    unsigned mismatches=0,compared=0;
    if(cap0_vacant_stock_crc32()!=UINT32_C(0xd77c3811))return 50;
    if(cap0_vacant_create(&recipe,200)!=CAP0_VACANT_OK)return 51;
    if(cap0_vacant_clone(&clone,&recipe,201,"VACANT COPY")!=CAP0_VACANT_OK)return 52;
    if(cap0_vacant_audit_moves(&recipe,NULL,&report)!=CAP0_VACANT_OK)return 53;
    for(unsigned input=0;input<63;input++){
        unsigned donor=recipe.donor_by_input[input];
        unsigned native_move=eng_ws_move8(donor,input);
        if(native_move!=recipe.wrestler.combat.input_to_move[input])mismatches++;
        compared++;
    }
    /* PREVIEW ONLY; no production attaching or fabricated certification. */
    if(cap0_runtime_init(&runtime,slots,101,true)!=CAP0_RT_OK)return 54;
    if(cap0_runtime_bind(&runtime,100,8502,&recipe.wrestler,0,CAP0_RT_MOVES|CAP0_RT_STATS)!=CAP0_RT_OK)return 55;
    for(unsigned input=0;input<64;input++){
        unsigned move=UINT32_MAX;
        if(!cap0_runtime_move_override(&runtime,100,input,&move) ||
            move!=recipe.wrestler.combat.input_to_move[input])return 56;
    }
    unsigned untouched=UINT32_MAX;
    if(cap0_runtime_move_override(&runtime,0,12,&untouched))return 57;
    if(cap0_runtime_at(&runtime,100)->certified)return 58;
    if(cap0_validate(&recipe.wrestler,true)!=CAP0_ERR_NOT_READY)return 59;
    if(cap0_validate(&clone.wrestler,true)!=CAP0_ERR_NOT_READY)return 60;
    printf("CP391 native: VACANT %u moves from %u donors; preview package 100 routes 64/64; stock slot untouched; %u/%u direct donor differences; visual gate CLOSED\n",
        report.unique_moves,report.distinct_donors,mismatches,compared);
    return mismatches?61:0;
}
