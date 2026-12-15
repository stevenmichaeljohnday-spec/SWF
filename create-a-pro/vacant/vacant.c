#include "vacant.h"
#include "../cap0/stock_1991_hex.h"
#include <string.h>
static uint8_t stock_byte(unsigned donor,unsigned input) {
    const char *h=cap0_stock_1991_hex[donor]+input*2u;
    unsigned a=(unsigned)((h[0]>='a') ? h[0]-'a'+10 : h[0]-'0');
    unsigned b=(unsigned)((h[1]>='a') ? h[1]-'a'+10 : h[1]-'0');
    return (uint8_t)((a<<4)|b);
}
static void clear_cert(cap0_wrestler *w) {
    w->assets.animation_mapped=false;
    w->assets.collision_verified=false;
    w->assets.visually_certified=false;
}
uint32_t cap0_vacant_stock_crc32(void) {
    uint32_t crc=0xFFFFFFFFu;
    for(unsigned i=0;i<12;i++)for(unsigned j=0;j<64;j++) {
        crc^=stock_byte(i,j);
        for(unsigned k=0;k<8;k++)crc=(crc>>1) ^ ((crc&1u)?UINT32_C(0xEDB88320):0u);
    }
    return ~crc;
}
cap0_vacant_status cap0_vacant_create(cap0_vacant_recipe *out,uint32_t id) {
    if(!out)return CAP0_VACANT_NULL;
    if(id<CAP0_STOCK_ROSTER||id==CAP0_ID_NONE)return CAP0_VACANT_RANGE;
    cap0_vacant_recipe made;memset(&made,0,sizeof(made));
    cap0_registry registry;cap0_wrestler storage[1],*w=NULL;
    if(cap0_registry_init(&registry,storage,1)!=CAP0_SUCCESS||
       cap0_spawn(&registry,id,CAP0_VACANT_NAME,&w)!=CAP0_SUCCESS||!w)
        return CAP0_VACANT_INVALID;
    made.wrestler=*w;
    for(unsigned i=0;i<CAP0_VACANT_SLOTS;i++) {
        /* Respect stock's unmapped inputs; otherwise pick independently from
         * one of the twelve original Golden Master donor input slots. */
        unsigned selected=0;
        if(stock_byte(0,i)!=CAP0_VACANT_UNMAPPED) {
            const unsigned first=(i*5u+3u)%CAP0_VACANT_STOCK;
            for(unsigned n=0;n<CAP0_VACANT_STOCK;n++) {
                unsigned candidate=(first+n)%CAP0_VACANT_STOCK;
                if(stock_byte(candidate,i)!=CAP0_VACANT_UNMAPPED) {
                    selected=candidate;break;
                }
            }
        }
        made.donor_by_input[i]=(uint8_t)selected;
        made.wrestler.combat.input_to_move[i]=stock_byte(selected,i);
    }
    clear_cert(&made.wrestler);
    *out=made;
    return CAP0_VACANT_OK;
}
cap0_vacant_status cap0_vacant_pick(cap0_vacant_recipe *r,unsigned input,unsigned donor) {
    if(!r)return CAP0_VACANT_NULL;
    if(input>=CAP0_VACANT_SLOTS||donor>=CAP0_VACANT_STOCK)return CAP0_VACANT_RANGE;
    r->donor_by_input[input]=(uint8_t)donor;
    r->wrestler.combat.input_to_move[input]=stock_byte(donor,input);
    clear_cert(&r->wrestler);
    return CAP0_VACANT_OK;
}
cap0_vacant_status cap0_vacant_clone(cap0_vacant_recipe *dst,const cap0_vacant_recipe *src,uint32_t id,const char *name) {
    if(!dst||!src||!name)return CAP0_VACANT_NULL;
    if(id<CAP0_STOCK_ROSTER||id==CAP0_ID_NONE||id==src->wrestler.id)return CAP0_VACANT_RANGE;
    if(!name[0]||strlen(name)>=CAP0_NAME_MAX)return CAP0_VACANT_INVALID;
    cap0_vacant_recipe result=*src;
    /* Use the CAP0 factory for independent duplication and reset of gates. */
    cap0_registry registry;cap0_wrestler storage[2];cap0_wrestler *clone=NULL;
    if(cap0_registry_init(&registry,storage,2)!=CAP0_SUCCESS)return CAP0_VACANT_INVALID;
    registry.items[0]=src->wrestler;registry.count=1;
    if(cap0_duplicate_as(&registry,src->wrestler.id,id,name,&clone)!=CAP0_SUCCESS || !clone)
        return CAP0_VACANT_INVALID;
    result.wrestler=*clone;
    *dst=result;
    return CAP0_VACANT_OK;
}
cap0_vacant_status cap0_vacant_tune(cap0_vacant_recipe *r,unsigned aggression,unsigned grappling,cap0_style style) {
    if(!r)return CAP0_VACANT_NULL;
    if(aggression>1000||grappling>1000||style>CAP0_STYLE_GIANT)return CAP0_VACANT_RANGE;
    r->wrestler.combat.ai_aggression_permille=(uint16_t)aggression;
    r->wrestler.combat.ai_grapple_permille=(uint16_t)grappling;
    r->wrestler.combat.style=style;
    clear_cert(&r->wrestler);
    return CAP0_VACANT_OK;
}
cap0_vacant_status cap0_vacant_audit_moves(const cap0_vacant_recipe *r,const uint8_t coverage[256],cap0_vacant_audit *out) {
    if(!r||!out)return CAP0_VACANT_NULL;
    uint8_t seen[256]={0};cap0_vacant_audit result={0};
    for(unsigned i=0;i<64;i++){
        unsigned donor=r->donor_by_input[i];
        if(donor>=12||r->wrestler.combat.input_to_move[i]!=stock_byte(donor,i))return CAP0_VACANT_CORRUPT;
        result.donor_mask|=1u<<donor;
        unsigned move=r->wrestler.combat.input_to_move[i];
        if(move==CAP0_VACANT_UNMAPPED)continue;
        result.assigned_inputs++;
        if(!seen[move]) {
            seen[move]=1;
            result.unique_moves++;
            if(!coverage||!coverage[move])result.unmapped_unique_moves++;
        }
    }
    for(unsigned i=0;i<12;i++)if(result.donor_mask&(1u<<i))result.distinct_donors++;
    *out=result;return CAP0_VACANT_OK;
}
