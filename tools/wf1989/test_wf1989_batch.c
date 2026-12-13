#include "wf1989_batch.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
    /* Dimensions below are synthetic test fixtures, NOT measured Superstars art. */
    wf89_actor batch[8];memset(batch,0,sizeof(batch));
    for(unsigned i=0;i<8;i++)
        batch[i]=(wf89_actor){(uint16_t)i,(uint16_t)(80+i),WF89_BODY_STANDARD,
                             WF89_SPRITES,100,68,100,31,98,45,85};
    /* Same rendering scale; Andre's AUTHORED art must be naturally larger. */
    batch[6].body_class=WF89_BODY_GIANT;
    batch[6].source_width=115;batch[6].source_height=135;
    batch[6].body_width=102;batch[6].body_height=124;
    batch[6].contact_x=50;batch[6].contact_y=133;
    assert(wf89_validate_batch(batch,8)==WF89_OK);
    wf89_size regular,giant;
    assert(wf89_actor_size(&batch[0],&regular)==WF89_OK);
    assert(wf89_actor_size(&batch[6],&giant)==WF89_OK);
    assert(giant.body_width>regular.body_width && giant.body_height>regular.body_height);
    assert(giant.height>regular.height);
    assert(wf89_native_ready(&batch[6])==WF89_PENDING);
    batch[6].evidence=WF89_SPRITES|WF89_ANIMATION|WF89_PALETTE|WF89_AVATAR|WF89_HUD|WF89_GEOMETRY;
    assert(wf89_native_ready(&batch[6])==WF89_OK);
    batch[7].native_slot=batch[6].native_slot;
    assert(wf89_validate_batch(batch,8)==WF89_BAD);
    batch[7].native_slot=87;
    batch[7].source_actor_id=batch[6].source_actor_id;
    assert(wf89_validate_batch(batch,8)==WF89_BAD);
    batch[7].source_actor_id=7;
    batch[6].contact_x=116;assert(wf89_validate_batch(batch,8)==WF89_BAD);
    batch[6].contact_x=50;
    batch[6].scale_percent=0;assert(wf89_actor_size(&batch[6],&giant)==WF89_BAD);
    batch[6].scale_percent=100;
    batch[6].body_width=116;assert(wf89_validate_batch(batch,8)==WF89_BAD);
    batch[6].body_width=102;
    assert(wf89_validate_batch(batch,8)==WF89_OK);
    assert(wf89_actor_size(&batch[6],NULL)==WF89_BAD);
    puts("CP422_SUPERSTARS_EIGHT_ACTOR_SIZE_GATES_PASS");
}
