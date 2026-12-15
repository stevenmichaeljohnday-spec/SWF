#include "swfrm_authored_speed.h"
#include <math.h>
#include <stdint.h>
int swfrm_authored_ordinal_at_step(const swfrm_authored_rate *r,float fps,
 uint32_t step,uint16_t *out){
 if(!r||!out||!r->original_frame_count||
    !isfinite(r->original_resource_speed)||r->original_resource_speed<0||
    r->original_resource_speed>500||r->resource_speed_type>1||
    !isfinite(fps)||fps<1||fps>1000)return -1;
 double step_rate=(r->resource_speed_type==0)?
    (double)r->original_resource_speed/(double)fps:
    (double)r->original_resource_speed;
 double frame=(double)step*step_rate;
 /* Never invent game-controlled looping/stopping after one source cycle. */
 if(!isfinite(frame)||frame>=(double)r->original_frame_count)return -2;
 *out=(uint16_t)floor(frame);
 return 0;
}
int swfrm_authored_pair_at_step(const swfrm_bank *bank,const swfrm_pair *p,
 const swfrm_authored_rate *a,const swfrm_authored_rate *b,float fps,
 uint32_t step,swfrm_authored_pose *out){
 if(!bank||!p||!a||!b||!out||
    a->source_sprite_id!=p->attacker.sprite_id||
    b->source_sprite_id!=p->receiver.sprite_id||
    a->original_frame_count!=p->attacker.frame_count||
    b->original_frame_count!=p->receiver.frame_count||
    swfrm_pair_preview_validate(bank,p))return -1;
 uint16_t ia=0,ib=0;
 if(swfrm_authored_ordinal_at_step(a,fps,step,&ia)||
    swfrm_authored_ordinal_at_step(b,fps,step,&ib))return -2;
 if(!swfrm_find(bank,p->attacker.actor_id,p->attacker.sprite_id,ia)||
    !swfrm_find(bank,p->receiver.actor_id,p->receiver.sprite_id,ib))return -3;
 swfrm_authored_pose result={0};
 result.source_game_step=step;
 result.attacker_source_ordinal=ia;
 result.receiver_source_ordinal=ib;
 result.default_resource_speed_sample=1;
 /* Other fields remain zero: no runtime source timing/impact authorization. */
 *out=result;return 0;
}
