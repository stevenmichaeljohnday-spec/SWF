#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include "../import_gate.h"
static uint8_t moves[64];
int main(void) {
 cap_pro_candidate c={.slot_id=64,.clone_of=CAP_UNKNOWN_SLOT,.donor_source="basicfun:24j2-0.118",.sprite_count=1,
  .move_bytes=moves,.move_byte_count=64,.animation_flags=CAP_REQUIRED_INPUT_FLAGS,.visual_certified=0};
 assert(cap_validate_candidate(NULL,0)==CAP_NULL);
 assert(cap_validate_candidate(&c,0)==CAP_OK);
 assert(cap_validate_candidate(&c,1)==CAP_INCOMPLETE_ANIMATIONS);
 c.animation_flags=CAP_COMPLETE_FLAGS;
 assert(cap_validate_candidate(&c,1)==CAP_NO_VISUAL_CERTIFICATION);
 c.visual_certified=1;
 assert(cap_validate_candidate(&c,1)==CAP_OK);
 c.clone_of=8;
 assert(cap_validate_candidate(&c,0)==CAP_CLONE);
 c.clone_of=CAP_UNKNOWN_SLOT;c.slot_id=3;
 assert(cap_validate_candidate(&c,0)==CAP_STOCK_SLOT);
 c.slot_id=64;c.sprite_count=0;
 assert(cap_validate_candidate(&c,0)==CAP_NO_SPRITES);
 c.sprite_count=2;c.move_byte_count=63;
 assert(cap_validate_candidate(&c,0)==CAP_NO_MOVES);
 c.move_byte_count=64;c.donor_source="";
 assert(cap_validate_candidate(&c,0)==CAP_NO_SOURCE);
 uint16_t occupied[]={12,64,100};
 assert(cap_check_slot(&c,occupied,3)==CAP_SLOT_OCCUPIED);
 c.slot_id=65;
 assert(cap_check_slot(&c,occupied,3)==CAP_OK);
 assert(cap_check_slot(&c,NULL,3)==CAP_SLOT_OCCUPIED);
 puts("CP382 Create-A-Pro import gate PASS");
 return 0;
}
