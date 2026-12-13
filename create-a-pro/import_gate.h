/* CP382 Create-A-Pro isolated import gate. Not integrated into Arcade. */
#ifndef CAP_IMPORT_GATE_H
#define CAP_IMPORT_GATE_H
#include <stdint.h>
#define CAP_STOCK_COUNT 12u
#define CAP_UNKNOWN_SLOT 0xffffu
#define CAP_REQUIRED_MOVE_BYTES 64u
#define CAP_ANIM_IDLE (1u<<0)
#define CAP_ANIM_WALK (1u<<1)
#define CAP_ANIM_RUN (1u<<2)
#define CAP_ANIM_GRAPPLE (1u<<3)
#define CAP_ANIM_REACTION (1u<<4)
#define CAP_ANIM_VICTIM (1u<<5)
#define CAP_ANIM_MIRRORED (1u<<6)
#define CAP_ANIM_CONTACT (1u<<7)
#define CAP_ANIM_RENDERED (1u<<8)
#define CAP_ANIM_COLLISION (1u<<9)
#define CAP_REQUIRED_INPUT_FLAGS (CAP_ANIM_IDLE|CAP_ANIM_WALK|CAP_ANIM_RUN|CAP_ANIM_GRAPPLE|CAP_ANIM_REACTION)
#define CAP_COMPLETE_FLAGS (CAP_REQUIRED_INPUT_FLAGS|CAP_ANIM_VICTIM|CAP_ANIM_MIRRORED|CAP_ANIM_CONTACT|CAP_ANIM_RENDERED|CAP_ANIM_COLLISION)
typedef enum {
 CAP_OK=0, CAP_NULL, CAP_STOCK_SLOT, CAP_CLONE, CAP_NO_SOURCE, CAP_NO_SPRITES,
 CAP_NO_MOVES, CAP_SLOT_OCCUPIED, CAP_INCOMPLETE_ANIMATIONS, CAP_NO_VISUAL_CERTIFICATION
} cap_gate_result;
typedef struct {
 uint16_t slot_id;
 uint16_t clone_of;
 const char *donor_source;
 uint32_t sprite_count;
 const uint8_t *move_bytes;
 uint32_t move_byte_count;
 uint32_t animation_flags;
 uint8_t visual_certified;
} cap_pro_candidate;
static inline cap_gate_result cap_check_slot(const cap_pro_candidate *c, const uint16_t *occupied, uint32_t occupied_count) {
 if(!c) return CAP_NULL;
 if(occupied_count && !occupied) return CAP_SLOT_OCCUPIED;
 for(uint32_t i=0;i<occupied_count;i++) if(occupied[i]==c->slot_id) return CAP_SLOT_OCCUPIED;
 return CAP_OK;
}
static inline cap_gate_result cap_validate_candidate(const cap_pro_candidate *c, int gameplay_release) {
 if(!c) return CAP_NULL;
 if(c->slot_id<CAP_STOCK_COUNT || c->slot_id==CAP_UNKNOWN_SLOT) return CAP_STOCK_SLOT;
 if(c->clone_of!=CAP_UNKNOWN_SLOT) return CAP_CLONE;
 if(!c->donor_source || !c->donor_source[0]) return CAP_NO_SOURCE;
 if(!c->sprite_count) return CAP_NO_SPRITES;
 if(!c->move_bytes || c->move_byte_count!=CAP_REQUIRED_MOVE_BYTES) return CAP_NO_MOVES;
 if(gameplay_release) {
  if((c->animation_flags & CAP_COMPLETE_FLAGS)!=CAP_COMPLETE_FLAGS) return CAP_INCOMPLETE_ANIMATIONS;
  if(!c->visual_certified) return CAP_NO_VISUAL_CERTIFICATION;
 }
 return CAP_OK;
}
#endif
