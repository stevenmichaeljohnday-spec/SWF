#include "cp448_move_events.h"
#include <limits.h>
int swf_move_event_validate(const swf_move_event *e,int require_verified){
 size_t i;
 if(!e||!e->source_actor_id||!e->source_animation_id||!e->native_event_id ||
    !e->active_frame_count||e->active_frame_count>36000u||e->phase_frames[0]!=0u ||
    e->phase_frames[4] >= e->active_frame_count ||
    e->attacker_grip_dx < -4096 ||e->attacker_grip_dx>4096||
    e->attacker_grip_dy < -4096 ||e->attacker_grip_dy>4096||
    e->victim_contact_dx < -4096 ||e->victim_contact_dx>4096||
    e->victim_contact_dy < -4096 ||e->victim_contact_dy>4096)return -1;
 for(i=1;i<5;i++)if(e->phase_frames[i]<=e->phase_frames[i-1])return -1;
 if(require_verified && !(e->verified_mapping && e->verified_attack_art &&
                            e->verified_victim_art))return -2;
 return 0;
}
int swf_move_event_sample(const swf_move_event *e,uint32_t frame,
 swf_move_sample *out,int require_verified){
 size_t i;int ret=swf_move_event_validate(e,require_verified);
 if(ret)return ret;
 if(!out ||frame>=e->active_frame_count)return -1;
 out->frame=frame;
 out->victim_dx=e->victim_contact_dx;
 out->victim_dy=e->victim_contact_dy;
 out->contact_now=(uint8_t)(frame==e->phase_frames[1]);
 out->phase=SWF_ACT_WINDUP;
 for(i=1;i<5;i++)if(frame>=e->phase_frames[i])out->phase=(swf_action_phase)(i+1);
 return 0;
}
