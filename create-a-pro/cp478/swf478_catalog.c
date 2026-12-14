#include "swf478_catalog.h"
#include <stdint.h>
#include <string.h>
#define SWF478_MAX_FRAMES 4096u
#define SWF478_MAX_TICKS 36000u
static int valid_source(swf478_source s){
 return s>=SWF478_SOURCE_WRESTLEFEST && s<=SWF478_SOURCE_RETROMANIA;
}
static int valid_atlas(const swf478_atlas_pin *pin,const swf477_image *atlas){
 if(!pin||!atlas||!atlas->rgba||!atlas->width||!atlas->height||
    atlas->width!=pin->atlas_width||atlas->height!=pin->atlas_height||
    (uint64_t)atlas->width*atlas->height>SIZE_MAX/4||
    atlas->length!=(size_t)atlas->width*atlas->height*4)return SWF478_INVALID;
 if(swf477_fnv64(atlas->rgba,atlas->length)!=pin->rgba_fnv64)return SWF478_PIN_MISMATCH;
 return SWF478_OK;
}
int swf478_validate_clip(const swf478_clip *clip,const swf478_atlas_pin *pin,
 const swf477_image *atlas,const swf476_profile *profile,
 int require_verified,uint32_t *total_ticks){
 if(!clip||!valid_source(clip->source)||!clip->actor_id||!clip->animation_id||
    !clip->frames||!clip->frame_count||clip->frame_count>SWF478_MAX_FRAMES||
    swf476_validate_profile(profile))return SWF478_INVALID;
 int a=valid_atlas(pin,atlas);if(a)return a;
 uint32_t sum=0;
 for(uint32_t i=0;i<clip->frame_count;i++){
  const swf478_frame_record *f=&clip->frames[i];
  if(f->ordinal!=i||!f->duration_ticks||f->duration_ticks>SWF478_MAX_TICKS||
     f->duration_ticks>SWF478_MAX_TICKS-sum)return SWF478_INVALID;
  const swf476_frame *g=&f->source_geometry;
  if(!g->width||!g->height||g->width>atlas->width||g->height>atlas->height||
     f->atlas_x>atlas->width-g->width||f->atlas_y>atlas->height-g->height)
   return SWF478_INVALID;
  swf476_frame converted={0};
  if(swf476_transform(profile,g,&converted)!=0)return SWF478_INVALID;
  sum+=f->duration_ticks;
 }
 if(require_verified){
  if(!clip->verified_provenance||!clip->verified_crosswalk||!clip->native_event_id)
   return SWF478_UNVERIFIED;
  for(uint32_t i=0;i<clip->frame_count;i++){
   const swf478_frame_record *f=&clip->frames[i];
   if(!f->measured_crop||!f->measured_landmarks||!f->measured_duration)
    return SWF478_UNVERIFIED;
  }
 }
 if(total_ticks)*total_ticks=sum;
 return SWF478_OK;
}
int swf478_sample_clip(const swf478_clip *clip,const swf478_atlas_pin *pin,
 const swf477_image *atlas,const swf476_profile *profile,
 uint32_t tick,int require_verified,swf478_sample *out){
 if(!out)return SWF478_INVALID;
 uint32_t total=0;
 int rc=swf478_validate_clip(clip,pin,atlas,profile,require_verified,&total);
 if(rc)return rc;
 if(tick>=total)return SWF478_OUTSIDE_CLIP;
 uint32_t elapsed=0,index=0;
 for(;index<clip->frame_count;index++){
  uint32_t duration=clip->frames[index].duration_ticks;
  if(tick-elapsed<duration)break;
  elapsed+=duration;
 }
 if(index>=clip->frame_count)return SWF478_INVALID;
 const swf478_frame_record *frame=&clip->frames[index];
 swf478_sample temp={0};
 temp.frame_index=index;temp.local_tick=tick-elapsed;temp.total_ticks=total;
 if(swf476_transform(profile,&frame->source_geometry,&temp.target_geometry)!=0)
  return SWF478_INVALID;
 if(swf477_extract_rect(atlas,frame->atlas_x,frame->atlas_y,
      frame->source_geometry.width,frame->source_geometry.height,
      &temp.source_pixels)!=0)return SWF478_INVALID;
 *out=temp;
 return SWF478_OK;
}
int swf478_validate_move_bridge(const swf478_clip *clip,const swf_move_event *move,
 uint32_t total_ticks,int require_verified){
 if(!clip||!move||!total_ticks||
    move->source_actor_id!=clip->actor_id||
    move->source_animation_id!=clip->animation_id||
    move->active_frame_count!=total_ticks||
    move->native_event_id!=clip->native_event_id)return SWF478_INVALID;
 int rc=swf_move_event_validate(move,require_verified);
 if(rc==-2)return SWF478_UNVERIFIED;
 if(rc)return SWF478_INVALID;
 if(require_verified){
  if(!clip->verified_provenance||!clip->verified_crosswalk||!clip->frames||
     !clip->frame_count||clip->frame_count>SWF478_MAX_FRAMES)
   return SWF478_UNVERIFIED;
  for(uint32_t i=0;i<clip->frame_count;i++){
   const swf478_frame_record *f=&clip->frames[i];
   if(!f->measured_crop||!f->measured_landmarks||!f->measured_duration)
    return SWF478_UNVERIFIED;
  }
 }
 return SWF478_OK;
}
void swf478_release_sample(swf478_sample *s){
 if(!s)return;
 swf477_image_free(&s->source_pixels);
 *s=(swf478_sample){0};
}
