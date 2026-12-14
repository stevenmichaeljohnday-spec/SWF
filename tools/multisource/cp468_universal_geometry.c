#include "cp468_universal_geometry.h"
#include <limits.h>
#include <string.h>

static const char *const keys[12]={
 "hulk_hogan","ultimate_warrior","jake_the_snake","big_boss_man",
 "hawk","animal","sgt_slaughter","mr_perfect","earthquake",
 "ted_dibiase","smash","crush"
};
static int valid_key(const char *s){
 if(!s)return 0;
 for(size_t i=0;i<48u;i++){
  const unsigned char c=(unsigned char)s[i];
  if(!c)return i>0;
  if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'||c=='-'))return 0;
 }
 return 0;
}
static int round_div(int64_t numer,int64_t denom,int32_t *out){
 if(denom<=0||!out)return -1;
 int64_t v=numer>=0?(numer+denom/2)/denom:-((-numer+denom/2)/denom);
 if(v>INT32_MAX||v<INT32_MIN)return -1;
 *out=(int32_t)v;return 0;
}
int swf468_find_reference(const char *key,uint16_t *height,uint16_t *width,
 uint16_t *inches){
 if(!valid_key(key)||!height||!width||!inches)return SWF468_INVALID;
 for(size_t i=0;i<12u;i++)if(!strcmp(key,keys[i])){
  const swf_geometry_profile *p=&swf_geometry_approved_1991[i];
  if(!p->visually_approved || p->source_year!=1991 ||
     !p->approved_height || !p->approved_width)return SWF468_MISMATCH;
  *height=p->approved_height;*width=p->approved_width;
  *inches=p->billed_inches;return SWF468_OK;
 }
 if(!strcmp(key,"andre_the_giant")){
  const swf_geometry_profile *p=&swf_geometry_approved_1989[1];
  if(!p->visually_approved||p->source_year!=1989)return SWF468_MISMATCH;
  *height=p->approved_height;*width=p->approved_width;
  *inches=p->billed_inches;return SWF468_OK;
 }
 return SWF468_UNVERIFIED;
}
int swf468_preview_height(uint16_t inches,uint16_t *out){
 /* Diagnostic/provisional only: retains established Hogan/Andre endpoints.
  * An original-game wrestler uses its individually approved target instead. */
 if(!out)return SWF468_INVALID;
 if(inches<66u||inches>88u)return SWF468_RANGE;
 int32_t delta;
 if(round_div(((int64_t)inches-SWF468_HOGAN_BILLED_IN)*
         (SWF468_ANDRE_APPROVED_PX-SWF468_HOGAN_APPROVED_PX),
         (SWF468_ANDRE_BILLED_IN-SWF468_HOGAN_BILLED_IN),&delta))return SWF468_RANGE;
 int32_t height=SWF468_HOGAN_APPROVED_PX+delta;
 if(height<80||height>140)return SWF468_RANGE;
 *out=(uint16_t)height;return SWF468_OK;
}
int swf468_calibrate(const swf468_request *r,swf468_profile *out){
 if(!r||!out||!valid_key(r->canonical_key)||
    !r->source_sha256_verified||!r->reference_pose_measured)return SWF468_UNVERIFIED;
 if(!r->base_standing_width_41||!r->base_standing_height_41||
    r->base_standing_width_41>1024u||r->base_standing_height_41>1024u||
    r->billed_inches<66u||r->billed_inches>88u)return SWF468_RANGE;
 swf468_profile p={0};
 memcpy(p.canonical_key,r->canonical_key,strlen(r->canonical_key)+1u);
 p.billed_inches=r->billed_inches;
 p.source_scale_percent=SWF468_SOURCE_SCALE;
 p.standing_width_41=r->base_standing_width_41;
 p.standing_height_41=r->base_standing_height_41;
 uint16_t approved_h=0,approved_w=0,approved_in=0;
 int reference=swf468_find_reference(r->canonical_key,&approved_h,&approved_w,&approved_in);
 if(reference==SWF468_OK){
  /* An existing 1991/1989 profile cannot be altered just by supplying a
   * contradictory billed height from the 2012 art or character data. */
  if(approved_in!=r->billed_inches)return SWF468_MISMATCH;
  p.target_standing_height=approved_h;
  p.approved_reference_width=approved_w;
  p.stature_status=SWF468_APPROVED_REFERENCE_STATURE;
  p.geometry_reviewed=1;
 }else if(reference==SWF468_UNVERIFIED){
  if(swf468_preview_height(r->billed_inches,&p.target_standing_height))return SWF468_RANGE;
  p.stature_status=SWF468_PROVISIONAL_STATURE;
  p.geometry_reviewed=0;
 }else return reference;
 /* Avoid extreme double-scaling, incorrect reference poses and accidental
  * fallback to giant/small artwork. Individual physical width still awaits
  * calibration; never squeeze sprite width to weight-based assumptions. */
 const uint32_t percent=(uint32_t)p.target_standing_height*100u/r->base_standing_height_41;
 if(percent<50u||percent>175u)return SWF468_RANGE;
 *out=p;return SWF468_OK;
}
static int profile_valid(const swf468_profile *p){
 return p&&valid_key(p->canonical_key)&&
        p->source_scale_percent==41u&&p->standing_height_41&&
        p->target_standing_height>=80u&&p->target_standing_height<=140u&&
        (p->stature_status==SWF468_PROVISIONAL_STATURE||
         p->stature_status==SWF468_APPROVED_REFERENCE_STATURE)&&
        !p->native_combat_authorized&&!p->source_timing_certified;
}
int swf468_map_point(const swf468_profile *p,swf468_point point,
 swf468_point src_foot,swf468_point dst_foot,swf468_point *out){
 if(!profile_valid(p)||!out)return SWF468_INVALID;
 const int64_t dx=(int64_t)point.x-src_foot.x;
 const int64_t dy=(int64_t)point.y-src_foot.y;
 int32_t x,y;
 if(round_div(dx*p->target_standing_height,p->standing_height_41,&x)||
    round_div(dy*p->target_standing_height,p->standing_height_41,&y))return SWF468_RANGE;
 if((int64_t)dst_foot.x+x>INT32_MAX||(int64_t)dst_foot.x+x<INT32_MIN||
    (int64_t)dst_foot.y+y>INT32_MAX||(int64_t)dst_foot.y+y<INT32_MIN)return SWF468_RANGE;
 *out=(swf468_point){dst_foot.x+x,dst_foot.y+y};return SWF468_OK;
}
int swf468_map_rect(const swf468_profile *p,const swf468_rect *src,
 swf468_point src_foot,swf468_point dst_foot,swf468_rect *out){
 if(!profile_valid(p)||!src||!out||!src->width||!src->height||
    src->width>4096u||src->height>4096u)return SWF468_INVALID;
 swf468_point top;
 if(swf468_map_point(p,(swf468_point){src->left,src->top},src_foot,dst_foot,&top))
   return SWF468_RANGE;
 int32_t w,h;
 if(round_div((int64_t)src->width*p->target_standing_height,
              p->standing_height_41,&w)||
    round_div((int64_t)src->height*p->target_standing_height,
              p->standing_height_41,&h)||
    w<1||h<1||w>4096||h>4096)return SWF468_RANGE;
 *out=(swf468_rect){top.x,top.y,(uint32_t)w,(uint32_t)h};
 return SWF468_OK;
}

int swf468_resize_argb_preview(const swf468_profile *p,
 const uint32_t *src,uint32_t w,uint32_t h,uint32_t *dst,size_t capacity,
 uint32_t *outw,uint32_t *outh){
 if(!profile_valid(p)||!src||!dst||!outw||!outh||src==dst||
    !w||!h||w>4096u||h>4096u)return SWF468_INVALID;
 int32_t rw,rh;
 if(round_div((int64_t)w*p->target_standing_height,p->standing_height_41,&rw)||
    round_div((int64_t)h*p->target_standing_height,p->standing_height_41,&rh)||
    rw<1||rh<1||rw>4096||rh>4096)return SWF468_RANGE;
 if(capacity<(size_t)rw*(size_t)rh)return SWF468_RANGE;
 /* Pixel values are copied exactly; only nearest-neighbour sample locations
  * vary. Staging deliberately avoids blending or changing body proportions. */
 for(uint32_t y=0;y<(uint32_t)rh;y++){
  uint32_t sy=(uint32_t)(((uint64_t)y*h)/(uint32_t)rh);
  for(uint32_t x=0;x<(uint32_t)rw;x++){
   uint32_t sx=(uint32_t)(((uint64_t)x*w)/(uint32_t)rw);
   dst[(size_t)y*(size_t)rw+x]=src[(size_t)sy*w+sx];
  }
 }
 *outw=(uint32_t)rw;*outh=(uint32_t)rh;
 return SWF468_OK;
}
