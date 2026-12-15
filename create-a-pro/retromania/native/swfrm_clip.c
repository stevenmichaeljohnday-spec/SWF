#include "swfrm_clip.h"
#include <stdint.h>
#include <limits.h>
int swfrm_clip_validate(const swfrm_bank *bank,const swfrm_clip *c,int gameplay){
 if(!bank||!c||!c->frame_count||!bank->frames||c->actor_id>=bank->actors)return -1;
 for(uint32_t i=0;i<c->frame_count;i++){
  if(!swfrm_find(bank,c->actor_id,c->sprite_id,(uint16_t)i))return -2;
 }
 if(c->frame_count<UINT16_MAX&&swfrm_find(bank,c->actor_id,c->sprite_id,c->frame_count))return -3;
 if(!gameplay)return 0;
 if(!c->timing_verified||!c->move_verified||!c->paired_art_verified||
    !c->native_event_id||!c->durations_ticks)return -4;
 uint64_t total=0;
 for(uint32_t i=0;i<c->frame_count;i++){
   if(!c->durations_ticks[i])return -5;
   total+=c->durations_ticks[i];
 }
 if(total>UINT32_MAX)return -6;
 return 0;
}
int swfrm_clip_frame_at_tick(const swfrm_bank *bank,const swfrm_clip *c,uint32_t tick,uint16_t *ordinal){
 if(!ordinal||swfrm_clip_validate(bank,c,1))return -1;
 uint32_t elapsed=0;
 for(uint32_t i=0;i<c->frame_count;i++){
  elapsed+=(uint32_t)c->durations_ticks[i];
  if(tick<elapsed){*ordinal=(uint16_t)i;return 0;}
 }
 return -2;
}
