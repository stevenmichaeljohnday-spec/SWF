#ifndef SWF_CP448_MOVE_EVENTS_H
#define SWF_CP448_MOVE_EVENTS_H
#include <stddef.h>
#include <stdint.h>
/* Deliberately explicit native-action mapping: source animation ordinals and
 * native input-command IDs have different domains. Unmapped means unavailable,
 * not an invitation to silently substitute stock combat. */
typedef enum {
 SWF_ACT_NONE=0,SWF_ACT_WINDUP=1,SWF_ACT_CONTACT=2,
 SWF_ACT_REACTION=3,SWF_ACT_RECOVERY=4,SWF_ACT_COMPLETE=5
} swf_action_phase;
typedef struct {
 uint32_t source_actor_id,source_animation_id,native_event_id;
 uint32_t active_frame_count;
 uint16_t phase_frames[5]; /* WINDUP, CONTACT, REACTION, RECOVERY, COMPLETE */
 int32_t attacker_grip_dx, attacker_grip_dy;
 int32_t victim_contact_dx,victim_contact_dy;
 uint8_t verified_mapping,verified_attack_art,verified_victim_art;
} swf_move_event;
typedef struct {
 swf_action_phase phase;
 uint32_t frame;
 int32_t victim_dx,victim_dy;
 uint8_t contact_now;
} swf_move_sample;
/* Returns -1 invalid, -2 not independently mapped/visually covered.
 * This library cannot certify gameplay from a visually matched donor pose. */
int swf_move_event_validate(const swf_move_event *event,int require_verified);
int swf_move_event_sample(const swf_move_event *event,uint32_t frame,
                          swf_move_sample *out,int require_verified);
#endif
