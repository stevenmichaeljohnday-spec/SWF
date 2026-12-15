#include "scene_timeline.h"
#include <stdint.h>
#include <string.h>
static int valid_view(swf_view v){return v>=SWF_VIEW_RING && v<=SWF_VIEW_STORYBOARD;}
static int valid_action(swf_action a){return a>=SWF_ACT_CAMERA && a<=SWF_ACT_TRANSITION;}
int swf_scene_validate(const swf_sequence *s){
 if(!s || !s->label || !s->label[0] || !s->duration_frames || (s->cue_count&&!s->cues))return SWF_SCENE_INVALID;
 if(s->cue_count>4096u)return SWF_SCENE_INVALID;
 for(size_t i=0;i<s->cue_count;i++){
  const swf_cue *c=&s->cues[i];
  if(c->frame>=s->duration_frames || (i&&c->frame<s->cues[i-1].frame) || !valid_action(c->action) || !valid_view(c->view))return SWF_SCENE_INVALID;
  if(c->action==SWF_ACT_CART_MOVE && c->prop!=SWF_PROP_CART)return SWF_SCENE_INVALID;
  if(c->action==SWF_ACT_CAPTION && !c->cue_id)return SWF_SCENE_INVALID;
 }
 return SWF_SCENE_OK;
}
int swf_scene_start(swf_player *p,const swf_sequence *s){
 if(!p || swf_scene_validate(s)!=SWF_SCENE_OK)return SWF_SCENE_INVALID;
 memset(p,0,sizeof *p);p->sequence=s;p->view=SWF_VIEW_RING;return SWF_SCENE_OK;
}
static void dispatch(swf_player *p,const swf_cue *c,swf_emit_fn callback,void *ctx){
 if(c->action==SWF_ACT_CAMERA || c->action==SWF_ACT_CUT || c->action==SWF_ACT_TRANSITION)p->view=c->view;
 if(c->action==SWF_ACT_CART_MOVE){p->cart_x=c->a;p->cart_y=c->b;p->cart_visible=1;}
 if(c->action==SWF_ACT_PROP_SET && c->prop==SWF_PROP_CART)p->cart_visible=(uint8_t)(c->a!=0);
 if(callback)callback(c,ctx);
}
int swf_scene_cart_at(const swf_sequence *s,uint32_t frame,int16_t *x,int16_t *y){
 if(!s || !x || !y || swf_scene_validate(s)!=SWF_SCENE_OK)return SWF_SCENE_INVALID;
 const swf_cue *prev=NULL,*next=NULL;
 for(size_t i=0;i<s->cue_count;i++){
  const swf_cue *c=&s->cues[i];if(c->action!=SWF_ACT_CART_MOVE)continue;
  if(c->frame<=frame)prev=c;
  if(c->frame>frame){next=c;break;}
 }
 if(!prev&&!next)return SWF_SCENE_INVALID;
 if(!prev)prev=next;
 if(!next)next=prev;
 if(next->frame==prev->frame){*x=prev->a;*y=prev->b;return SWF_SCENE_OK;}
 const int64_t d=(int64_t)(frame-prev->frame),span=(int64_t)(next->frame-prev->frame);
 *x=(int16_t)((int64_t)prev->a+((int64_t)(next->a-prev->a)*d)/span);
 *y=(int16_t)((int64_t)prev->b+((int64_t)(next->b-prev->b)*d)/span);
 return SWF_SCENE_OK;
}
int swf_scene_advance(swf_player *p,uint32_t frames,swf_emit_fn callback,void *ctx){
 if(!p || !p->sequence)return SWF_SCENE_INVALID;
 if(p->finished)return SWF_SCENE_OK;
 const uint32_t end=p->sequence->duration_frames;
 if(frames>UINT32_MAX-p->frame)return SWF_SCENE_OVERFLOW;
 uint32_t target=p->frame+frames;if(target>=end)target=end;
 while(p->next_cue<p->sequence->cue_count && p->sequence->cues[p->next_cue].frame<=target &&
       p->sequence->cues[p->next_cue].frame<end){
  dispatch(p,&p->sequence->cues[p->next_cue],callback,ctx);p->next_cue++;
 }
 if(p->cart_visible){int16_t x,y;if(swf_scene_cart_at(p->sequence,target,&x,&y)==SWF_SCENE_OK){p->cart_x=x;p->cart_y=y;}}
 p->frame=target;p->finished=(uint8_t)(target==end);return SWF_SCENE_OK;
}
