#include "wf2012_pair.h"
#include <string.h>
wf2012_pair_status wf2012_pair_at(const wf2012_anim *rows,size_t count,
 uint16_t attacker_id,unsigned attacker_ordinal,wf2012_pair_sample *out)
{
 const wf2012_anim *a=0,*v=0;
 if(!rows||!count||!out)return WF2012_PAIR_BAD_INPUT;
 memset(out,0,sizeof(*out));
 if(wf2012_anim_get(rows,count,attacker_id,&a)!=WF2012_OK ||
    !a||!a->frame_count||a->frame_count>WF2012_MAX_FRAMES||
    attacker_ordinal>=a->frame_count)return WF2012_PAIR_BAD_INPUT;
 if(a->opposing_anim<0)return WF2012_PAIR_NONE;
 if(wf2012_anim_get(rows,count,(uint16_t)a->opposing_anim,&v)!=WF2012_OK)
    return WF2012_PAIR_EXTERNAL;
 if(!v||!v->frame_count||v->frame_count>WF2012_MAX_FRAMES)
    return WF2012_PAIR_MISSING;
 if(v->opposing_anim!=a->id)return WF2012_PAIR_NOT_RECIPROCAL;
 /* Phase bins are ordinal-based; no 2012 FPS or contact timing is inferred. */
 unsigned vi=(unsigned)((uint64_t)attacker_ordinal*v->frame_count/a->frame_count);
 int16_t as=-1,vs=-1;
 if(wf2012_sprite_get(rows,count,a->id,attacker_ordinal,&as)!=WF2012_OK||
    wf2012_sprite_get(rows,count,v->id,vi,&vs)!=WF2012_OK||
    as<0||vs<0)return WF2012_PAIR_MISSING;
 out->attacker_anim=a->id;out->victim_anim=v->id;
 out->attacker_ordinal=(uint8_t)attacker_ordinal;out->victim_ordinal=(uint8_t)vi;
 out->attacker_sprite=as;out->victim_sprite=vs;
 out->source_xoffset=a->xoffset_2012;
 out->attacker_facing=a->facing;out->victim_facing=a->opposing_facing;
 out->attacker_bottom_priority=a->bottom_priority;
 out->attacker_upper_priority=a->upper_priority;
 out->victim_bottom_priority=v->bottom_priority;
 out->victim_upper_priority=v->upper_priority;
 out->source_hurt_timming=a->hurt_timming_2012;
 return WF2012_PAIR_OK;
}
