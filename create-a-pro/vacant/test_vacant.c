#include "vacant.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    assert(cap0_vacant_stock_crc32()==UINT32_C(0xd77c3811));
    cap0_vacant_recipe master={0},a={0},b={0};
    assert(cap0_vacant_create(&master,200)==CAP0_VACANT_OK);
    assert(!strcmp(master.wrestler.name,"VACANT"));
    assert(master.wrestler.combat.ai_aggression_permille==500);
    assert(master.wrestler.combat.ai_grapple_permille==500);
    assert(!master.wrestler.assets.visually_certified);
    assert(cap0_validate(&master.wrestler,true)==CAP0_ERR_NOT_READY);
    cap0_vacant_audit audit;
    assert(cap0_vacant_audit_moves(&master,NULL,&audit)==CAP0_VACANT_OK);
    assert(audit.assigned_inputs>0 && audit.unique_moves>0);
    assert(audit.distinct_donors>=4 && audit.distinct_donors<=12);
    assert(audit.unmapped_unique_moves==audit.unique_moves);
    uint8_t move_coverage[256]={0};
    for(unsigned i=0;i<64;i++)move_coverage[master.wrestler.combat.input_to_move[i]]=1;
    assert(cap0_vacant_audit_moves(&master,move_coverage,&audit)==CAP0_VACANT_OK);
    assert(audit.unmapped_unique_moves==0);
    assert(cap0_validate(&master.wrestler,true)==CAP0_ERR_NOT_READY);
    assert(cap0_vacant_clone(&a,&master,201,"MACHO SAMPLE")==CAP0_VACANT_OK);
    assert(cap0_vacant_clone(&b,&master,202,"POWER SAMPLE")==CAP0_VACANT_OK);
    assert(a.wrestler.parent_id==200&&b.wrestler.parent_id==200);
    assert(a.wrestler.origin==CAP0_ORIGIN_DUPLICATED);
    assert(cap0_vacant_pick(&a,12,3)==CAP0_VACANT_OK);
    assert(cap0_vacant_pick(&b,12,8)==CAP0_VACANT_OK);
    assert(cap0_vacant_tune(&a,850,320,CAP0_STYLE_AGILE)==CAP0_VACANT_OK);
    assert(cap0_vacant_tune(&b,250,800,CAP0_STYLE_POWERHOUSE)==CAP0_VACANT_OK);
    assert(a.wrestler.combat.ai_aggression_permille!=b.wrestler.combat.ai_aggression_permille);
    assert(memcmp(&master.wrestler.combat,&a.wrestler.combat,sizeof(a.wrestler.combat))!=0);
    assert(cap0_vacant_audit_moves(&a,NULL,&audit)==CAP0_VACANT_OK);
    assert(cap0_vacant_audit_moves(&b,NULL,&audit)==CAP0_VACANT_OK);
    assert(cap0_vacant_pick(&a,64,0)==CAP0_VACANT_RANGE);
    assert(cap0_vacant_pick(&a,2,12)==CAP0_VACANT_RANGE);
    assert(cap0_vacant_tune(&a,1001,500,CAP0_STYLE_GENERIC)==CAP0_VACANT_RANGE);
    a.donor_by_input[12]=13;
    assert(cap0_vacant_audit_moves(&a,NULL,&audit)==CAP0_VACANT_CORRUPT);
    a.donor_by_input[12]=3;
    assert(cap0_vacant_audit_moves(&a,NULL,&audit)==CAP0_VACANT_OK);
    for(unsigned i=0;i<4096;i++){
        cap0_vacant_recipe clone;
        assert(cap0_vacant_clone(&clone,&master,1000u+i,"CLONE")==CAP0_VACANT_OK);
        assert(cap0_vacant_pick(&clone,i%64,i%12)==CAP0_VACANT_OK);
        assert(cap0_vacant_tune(&clone,i%1001,(i*17)%1001,CAP0_STYLE_BRAWLER)==CAP0_VACANT_OK);
        assert(cap0_vacant_audit_moves(&clone,NULL,&audit)==CAP0_VACANT_OK);
        assert(!clone.wrestler.assets.visually_certified);
    }
    printf("CP391 VACANT PASS: ROM CRC=d77c3811; %u inputs; %u donor styles; 4096 independent clones; all visual gates closed\n",
           CAP0_VACANT_SLOTS,CAP0_VACANT_STOCK);
    return 0;
}
