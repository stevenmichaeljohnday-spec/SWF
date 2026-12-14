#include "swf476_geometry.h"
#include <limits.h>
/* Round to nearest, halves away from zero. All calculations use integer ratios. */
static int coord(int32_t v, uint32_t a, uint32_t b, int32_t *out){
 if(!a||!b||!out)return -1;
 int64_t n=(int64_t)v*(int64_t)b;
 int64_t rounded=(n>=0 ? (n+(int64_t)a/2)/a : -((-n+(int64_t)a/2)/a));
 if(rounded<INT32_MIN||rounded>INT32_MAX)return -1;
 *out=(int32_t)rounded;return 0;
}
static int dimension(uint32_t v,uint32_t a,uint32_t b,uint32_t *out){
 if(!a||!b||!v||!out)return -1;
 uint64_t n=(uint64_t)v*b+(a/2u);
 uint64_t q=n/a;if(!q||q>INT32_MAX)return -1;
 *out=(uint32_t)q;return 0;
}
int swf476_validate_profile(const swf476_profile *p){
 return (!p||!p->base_w||!p->base_h||!p->target_w||!p->target_h||
 p->base_w>16384||p->base_h>16384||p->target_w>16384||p->target_h>16384)?-1:0;
}
static int point(const swf476_profile*p,swf476_point in,swf476_point*out){
 return coord(in.x,p->base_w,p->target_w,&out->x)||coord(in.y,p->base_h,p->target_h,&out->y)?-1:0;
}
int swf476_transform(const swf476_profile *p,const swf476_frame *in,swf476_frame *out){
 swf476_frame t;
 if(swf476_validate_profile(p)||!in||!out||!in->width||!in->height||
 in->width>16384||in->height>16384||in->collision.w<0||in->collision.h<0)return -1;
 if(dimension(in->width,p->base_w,p->target_w,&t.width)||
 dimension(in->height,p->base_h,p->target_h,&t.height)||
 point(p,in->foot,&t.foot)||point(p,in->grip,&t.grip)||
 point(p,in->impact,&t.impact)||
 coord(in->collision.x,p->base_w,p->target_w,&t.collision.x)||
 coord(in->collision.y,p->base_h,p->target_h,&t.collision.y)||
 coord(in->collision.w,p->base_w,p->target_w,&t.collision.w)||
 coord(in->collision.h,p->base_h,p->target_h,&t.collision.h))return -1;
 *out=t;return 0;
}
