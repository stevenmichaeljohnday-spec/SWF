#ifndef WF2012_ANIM_H
#define WF2012_ANIM_H
#include <stdint.h>
#include <stddef.h>
#define WF2012_MAX_FRAMES 24u
typedef struct {uint16_t id;uint8_t frame_count;int16_t frames[WF2012_MAX_FRAMES];int16_t opposing_anim;float xoffset_2012,facing,opposing_facing;uint16_t bottom_priority,upper_priority;float hurt_timming_2012;} wf2012_anim;
typedef enum {WF2012_OK=0,WF2012_NO_ANIM,WF2012_BAD_FRAME,WF2012_BAD_TABLE} wf2012_status;
wf2012_status wf2012_anim_get(const wf2012_anim*,size_t,uint16_t,const wf2012_anim**);
wf2012_status wf2012_sprite_get(const wf2012_anim*,size_t,uint16_t,unsigned,int16_t*);
wf2012_status wf2012_validate(const wf2012_anim*,size_t,unsigned);
#endif
