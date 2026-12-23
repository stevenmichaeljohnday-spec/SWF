#ifndef SWFRM_NATIVE_COMBAT_TAP_H
#define SWFRM_NATIVE_COMBAT_TAP_H
#include "engine.h"
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
/* Native state differences ONLY. Not evidence of donor move contact, cause
 * of damage, or a licence to alter Golden Master match state. */
typedef enum {
 SWFRM_NATIVE_ACTIVE=1, SWFRM_NATIVE_WRESTLER=2,
 SWFRM_NATIVE_STATE=3, SWFRM_NATIVE_MOVE=4,
 SWFRM_NATIVE_REACTION=5, SWFRM_NATIVE_HEALTH=6,
 SWFRM_NATIVE_PENDING_DAMAGE=7, SWFRM_NATIVE_GRAPPLE=8,
 SWFRM_NATIVE_OPPONENT=9, SWFRM_NATIVE_PIN=10,
 SWFRM_NATIVE_ELIMINATION=11, SWFRM_NATIVE_RESULT=12
} swfrm_native_change_kind;
#define SWFRM_NATIVE_CHANGE_KINDS 12u
#define SWFRM_NATIVE_BATCH_MAX (ENG_MAX_OBJS*SWFRM_NATIVE_CHANGE_KINDS)
typedef struct {
 int64_t frame;
 uint16_t kind,slot;
 int32_t old_value,new_value;
 int32_t native_wrestler,opponent_slot,partner_slot;
 uint16_t state,move_id,react_id;
} swfrm_native_change;
typedef struct {
 int64_t frame;
 size_t count;
 swfrm_native_change changes[SWFRM_NATIVE_BATCH_MAX];
} swfrm_native_change_batch;
typedef struct {
 FILE *csv;
 uint64_t frames,changes,kind_counts[SWFRM_NATIVE_CHANGE_KINDS+1u];
 uint8_t enabled,failed;
} swfrm_native_tap;
enum {SWFRM_TAP_OK=0,SWFRM_TAP_INVALID=-1,SWFRM_TAP_OVERFLOW=-2,SWFRM_TAP_IO=-3};
int swfrm_native_changes(const eng_state*,const eng_state*,swfrm_native_change_batch*);
int swfrm_native_tap_open(swfrm_native_tap*,const char*);
int swfrm_native_tap_observe(const eng_state*,const eng_state*,void*);
int swfrm_native_tap_close(swfrm_native_tap*);
#endif
