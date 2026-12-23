#include "cp468_universal_geometry.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
static swf468_request req(const char *key,uint16_t inches,uint16_t w,uint16_t h){
 swf468_request r={0};
 snprintf(r.canonical_key,sizeof r.canonical_key,"%s",key);
 r.billed_inches=inches;r.base_standing_width_41=w;r.base_standing_height_41=h;
 r.source_sha256_verified=1;r.reference_pose_measured=1;
 return r;
}
int main(void){
 const uint16_t approved[12]={106,99,103,105,101,99,105,101,106,101,99,105};
 const uint16_t widths[12]={54,56,54,59,54,57,56,48,64,55,57,59};
 const char *const keys[12]={"hulk_hogan","ultimate_warrior","jake_the_snake","big_boss_man",
  "hawk","animal","sgt_slaughter","mr_perfect","earthquake","ted_dibiase","smash","crush"};
 for(unsigned i=0;i<12;i++){
  uint16_t h=0,w=0,b=0;
  assert(swf468_find_reference(keys[i],&h,&w,&b)==SWF468_OK);
  assert(h==approved[i]&&w==widths[i]);
  assert(b==swf_geometry_approved_1991[i].billed_inches);
  swf468_request r=req(keys[i],b,53,100);swf468_profile p={0};
  assert(swf468_calibrate(&r,&p)==SWF468_OK);
  assert(p.target_standing_height==h&&p.approved_reference_width==w);
  assert(p.stature_status==SWF468_APPROVED_REFERENCE_STATURE);
  assert(p.geometry_reviewed==1);
 }
 uint16_t h=0,w=0,b=0;
 assert(swf468_find_reference("andre_the_giant",&h,&w,&b)==SWF468_OK);
 assert(h==118&&w==56&&b==88);
 assert(swf468_preview_height(79,&h)==SWF468_OK&&h==106);
 assert(swf468_preview_height(88,&h)==SWF468_OK&&h==118);
 assert(swf468_preview_height(72,&h)==SWF468_OK&&h==97);
 assert(swf468_preview_height(74,&h)==SWF468_OK&&h==99);
 /* Actual original Savage idle.sst at 41%: 132x241 -> 54x99.
  * Billed 72 in is just a provisional hypothetical, NEVER approved stature. */
 swf468_request r=req("randy_savage",72,54,99);swf468_profile p={0};
 assert(swf468_calibrate(&r,&p)==SWF468_OK);
 assert(p.target_standing_height==97&&p.stature_status==SWF468_PROVISIONAL_STATURE);
 assert(!p.geometry_reviewed&&!p.native_combat_authorized&&!p.source_timing_certified);
 swf468_rect pose={30,20,54,99},transformed={0};
 swf468_point foot={57,119},destination={112,190};
 assert(swf468_map_rect(&p,&pose,foot,destination,&transformed)==SWF468_OK);
 assert(transformed.width==53&&transformed.height==97);
 swf468_point mapped={0};
 assert(swf468_map_point(&p,foot,foot,destination,&mapped)==SWF468_OK);
 assert(mapped.x==destination.x&&mapped.y==destination.y);
 const swf468_point head={57,20};
 assert(swf468_map_point(&p,head,foot,destination,&mapped)==SWF468_OK);
 assert(mapped.y==93); /* 190 - 97 */
 /* Every source animation pose uses same 97/99 correction, not per-pose fit. */
 const swf468_rect punching={30,20,77,98};
 assert(swf468_map_rect(&p,&punching,foot,destination,&transformed)==SWF468_OK);
 assert(transformed.width==75&&transformed.height==96);
 assert(swf468_preview_height(70,&h)==SWF468_OK&&h<97);
 r=req("randy_savage",74,54,99);
 assert(swf468_calibrate(&r,&p)==SWF468_OK);
 assert(p.target_standing_height==99);
 /* Native nearest neighbour pixel resize uses one uniform ratio, no palette edits.
  * A 2012-derived 41% pose is the input: it is never scaled by 0.41 again. */
 swf468_request hogan=req("hulk_hogan",79,54,99);
 swf468_profile hp={0};assert(swf468_calibrate(&hogan,&hp)==SWF468_OK);
 uint32_t rgba[90]={0};for(unsigned i=0;i<90;i++)rgba[i]=0xff000000u|((i*397u)&0xffffffu);
 uint32_t dest[200]={0};uint32_t rw=777,rh=777;
 assert(swf468_resize_argb_preview(&hp,rgba,9,10,dest,200,&rw,&rh)==SWF468_OK);
 assert(rw==10&&rh==11);
 for(unsigned y=0;y<rh;y++)for(unsigned x=0;x<rw;x++){
  unsigned sx=(unsigned)(((uint64_t)x*9)/rw),sy=(unsigned)(((uint64_t)y*10)/rh);
  assert(dest[y*rw+x]==rgba[sy*9+sx]);
 }
 uint32_t old=dest[0];rw=777;rh=777;
 assert(swf468_resize_argb_preview(&hp,rgba,9,10,dest,99,&rw,&rh)==SWF468_RANGE);
 assert(dest[0]==old&&rw==777&&rh==777);
 /* Known source reference cannot silently turn a 79in Hogan into 72in. */
 r=req("hulk_hogan",72,54,99);swf468_profile prior=p;
 assert(swf468_calibrate(&r,&p)==SWF468_MISMATCH);
 assert(!memcmp(&p,&prior,sizeof p));
 r=req("randy_savage",72,54,99);r.reference_pose_measured=0;
 assert(swf468_calibrate(&r,&p)==SWF468_UNVERIFIED);
 assert(!memcmp(&p,&prior,sizeof p));
 r=req("randy_savage",72,54,30);
 assert(swf468_calibrate(&r,&p)==SWF468_RANGE);
 assert(!memcmp(&p,&prior,sizeof p));
 assert(swf468_find_reference("randy_savage",&h,&w,&b)==SWF468_UNVERIFIED);
 assert(swf468_preview_height(89,&h)==SWF468_RANGE);
 /* Source geometry uses stable ankle anchors and 64-bit overflow gates. */
 assert(swf468_map_point(&prior,(swf468_point){INT32_MAX,0},
 (swf468_point){0,0},(swf468_point){INT32_MAX,0},&mapped)==SWF468_RANGE);
 assert(swf468_map_point(&prior,(swf468_point){0,0},
 (swf468_point){0,0},(swf468_point){0,0},NULL)==SWF468_INVALID);
 puts("CP468 PASS: 13 exact approved reference profiles, 41% source staging, per-wrestler uniform scale, stature ranking, fixed foot/contact anchors, fail-closed gates");
 return 0;
}
