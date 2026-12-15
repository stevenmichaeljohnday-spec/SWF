#include "cp450_contact_lab.h"
#include <stdlib.h>
#include <limits.h>
#define SWF_CONTACT_MAX_SIDE 768
#define SWF_CONTACT_INF UINT16_MAX
typedef struct {uint16_t d,x,y;} cell;
static int valid(const swf_contact_image *p){
 if(!p||!p->rgba||!p->width||!p->height||
    p->width>SWF_CONTACT_MAX_SIDE||p->height>SWF_CONTACT_MAX_SIDE||
    p->stride_bytes<(size_t)p->width*4u||
    p->stride_bytes>(size_t)SWF_CONTACT_MAX_SIDE*16u||
    !p->alpha_threshold)return 0;
 return (int64_t)p->left+p->width<=INT32_MAX &&
        (int64_t)p->top+p->height<=INT32_MAX;
}
static int opaque(const swf_contact_image *p,uint32_t x,uint32_t y){
 return p->rgba[(size_t)y*p->stride_bytes+(size_t)x*4u+3u]>=p->alpha_threshold;
}
static void update(cell *to,const cell *from){
 if(from->d!=SWF_CONTACT_INF && (uint32_t)from->d+1u<to->d){
  to->d=(uint16_t)(from->d+1u);to->x=from->x;to->y=from->y;
 }
}
int swf_contact_measure(const swf_contact_image *a,const swf_contact_image *b,
 swf_contact_measurement *out){
 if(!valid(a)||!valid(b)||!out)return SWF_CONTACT_INVALID;
 int64_t ox=a->left<b->left?a->left:b->left;
 int64_t oy=a->top<b->top?a->top:b->top;
 int64_t rx=(int64_t)a->left+a->width>(int64_t)b->left+b->width?
   (int64_t)a->left+a->width:(int64_t)b->left+b->width;
 int64_t ry=(int64_t)a->top+a->height>(int64_t)b->top+b->height?
   (int64_t)a->top+a->height:(int64_t)b->top+b->height;
 int64_t ww=rx-ox,hh=ry-oy;
 if(ww<=0||hh<=0||ww>SWF_CONTACT_MAX_SIDE||hh>SWF_CONTACT_MAX_SIDE)
  return SWF_CONTACT_RANGE;
 uint32_t w=(uint32_t)ww,h=(uint32_t)hh;
 cell *field=malloc((size_t)w*h*sizeof(*field));
 if(!field)return SWF_CONTACT_UNAVAILABLE;
 for(size_t i=0;i<(size_t)w*h;i++)field[i]=(cell){SWF_CONTACT_INF,0,0};
 swf_contact_measurement tmp={0};
 for(uint32_t y=0;y<b->height;y++)for(uint32_t x=0;x<b->width;x++){
  if(!opaque(b,x,y))continue;
  uint32_t wx=(uint32_t)((int64_t)b->left+x-ox);
  uint32_t wy=(uint32_t)((int64_t)b->top+y-oy);
  field[(size_t)wy*w+wx]=(cell){0,(uint16_t)wx,(uint16_t)wy};
  tmp.victim_opaque++;
 }
 if(!tmp.victim_opaque){free(field);return SWF_CONTACT_UNAVAILABLE;}
 for(uint32_t y=0;y<h;y++)for(uint32_t x=0;x<w;x++){
  cell *c=&field[(size_t)y*w+x];
  if(x)update(c,c-1);
  if(y)update(c,c-w);
 }
 for(uint32_t y=h;y-->0;)for(uint32_t x=w;x-->0;){
  cell *c=&field[(size_t)y*w+x];
  if(x+1<w)update(c,c+1);
  if(y+1<h)update(c,c+w);
 }
 tmp.nearest_manhattan_px=UINT32_MAX;
 for(uint32_t y=0;y<a->height;y++)for(uint32_t x=0;x<a->width;x++){
  if(!opaque(a,x,y))continue;
  uint32_t wx=(uint32_t)((int64_t)a->left+x-ox);
  uint32_t wy=(uint32_t)((int64_t)a->top+y-oy);
  const cell *c=&field[(size_t)wy*w+wx];
  tmp.attacker_opaque++;
  if(c->d==0)tmp.overlap_opaque++;
  if(c->d<tmp.nearest_manhattan_px){
   tmp.nearest_manhattan_px=c->d;
   tmp.attacker_nearest_x=(int32_t)(ox+wx);
   tmp.attacker_nearest_y=(int32_t)(oy+wy);
   tmp.victim_nearest_x=(int32_t)(ox+c->x);
   tmp.victim_nearest_y=(int32_t)(oy+c->y);
  }
 }
 free(field);
 if(!tmp.attacker_opaque||tmp.nearest_manhattan_px==UINT32_MAX)
  return SWF_CONTACT_UNAVAILABLE;
 tmp.source_only=1;
 *out=tmp;return SWF_CONTACT_OK;
}
int swf_contact_propose_translation(const swf_contact_image *a,
 const swf_contact_image *b,const swf_contact_landmarks *landmarks,
 int32_t max_correction,swf_contact_translation *out){
 if(!valid(a)||!valid(b)||!landmarks||!out||
    max_correction<0||max_correction>512||
    !landmarks->reviewed_landmarks||
    landmarks->attacker_local.x<0||landmarks->attacker_local.y<0||
    landmarks->victim_local.x<0||landmarks->victim_local.y<0||
    (uint32_t)landmarks->attacker_local.x>=a->width||
    (uint32_t)landmarks->attacker_local.y>=a->height||
    (uint32_t)landmarks->victim_local.x>=b->width||
    (uint32_t)landmarks->victim_local.y>=b->height)
  return SWF_CONTACT_INVALID;
 if(!opaque(a,(uint32_t)landmarks->attacker_local.x,(uint32_t)landmarks->attacker_local.y)||
    !opaque(b,(uint32_t)landmarks->victim_local.x,(uint32_t)landmarks->victim_local.y))
  return SWF_CONTACT_UNAVAILABLE;
 int64_t dx=(int64_t)a->left+landmarks->attacker_local.x-b->left-landmarks->victim_local.x;
 int64_t dy=(int64_t)a->top+landmarks->attacker_local.y-b->top-landmarks->victim_local.y;
 if(dx>max_correction||dx<-(int64_t)max_correction||
    dy>max_correction||dy<-(int64_t)max_correction)
  return SWF_CONTACT_RANGE;
 *out=(swf_contact_translation){(int32_t)dx,(int32_t)dy,1,1};
 return SWF_CONTACT_OK;
}
