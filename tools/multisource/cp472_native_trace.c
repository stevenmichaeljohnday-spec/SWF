#include "cp472_native_trace.h"
#include <inttypes.h>
int swf472_native_trace_header(FILE *out){
 if(!out)return -1;
 return fputs("native_frame,slot,wrestler,scene,hotspot_sx,hotspot_sy,world_x16,world_y16,world_z16,cam_x16,cam_y16,landed_flag,state,animation_selector,animation_frame,move_id,reaction_id,partner,hold_count,hit_mask\n",out)<0?-1:0;
}
int swf472_native_trace_frame(FILE *out,const eng_state *st){
 if(!out||!st)return -1;
 /* Ring scene 0 only; Rumble excluded from the experimental trace. */
 if(st->scene!=0||st->rumble_phase!=0)return 0;
 int n=0;
 for(int i=0;i<ENG_MAX_OBJS;i++){
  const eng_obj *o=&st->obj[i];
  if(!o->active||o->wrestler<0)continue;
  /* Native projected hotspot is NOT a measured floor/sole sprite point. */
  if(fprintf(out,"%" PRId64 ",%d,%d,%d,%d,%d,%" PRId32 ",%" PRId32
     ",%" PRId32 ",%" PRId32 ",%" PRId32 ",%u,%u,%u,%u,%u,%u,%d,%u,%u\n",
     st->frame,i,o->wrestler,st->scene,o->sx,o->sy,o->x,o->y,o->z,
     st->cam_x,st->cam_y,(unsigned)o->landed,(unsigned)o->state,
     (unsigned)o->anim_sel,(unsigned)o->frame,(unsigned)o->move_id,
     (unsigned)o->react_id,o->partner,(unsigned)o->hold_t,(unsigned)o->hit_mask)<0)
     return -1;
  n++;
 }
 return n;
}
#include <stdlib.h>
int swf472_optional_native_trace(const eng_state *st){
 const char *dest=getenv("SWF472_NATIVE_TRACE_CSV");
 if(!dest||!*dest)return 0;
 static FILE *stream;
 static int initialized;
 if(!initialized){
  initialized=1;
  stream=fopen(dest,"wb");
  if(!stream)return -1;
  if(swf472_native_trace_header(stream))return -1;
 }
 if(!stream)return -1;
 const int rc=swf472_native_trace_frame(stream,st);
 if(rc<0)return -1;
 if(st && ((st->frame & 63)==0) && fflush(stream)!=0)return -1;
 return rc;
}
