#include "cp448_geometry.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 unsigned i;uint32_t src[54*106],dst[200*200],before[200*200];
 swf_point pt,anchor={100,150};swf_transformed_pose out;
 const swf_geometry_profile *h=&swf_geometry_approved_1991[0];
 for(i=0;i<12;i++){
  const swf_geometry_profile *p=&swf_geometry_approved_1991[i];
  swf_pose pose={0,0,p->canonical_width,p->canonical_height,{(int32_t)p->canonical_width/2,(int32_t)p->canonical_height}};
  assert(swf_geometry_valid(p));
  assert(!swf_geometry_pose(p,&pose,anchor,&out));
  assert(out.width==p->approved_width &&out.height==p->approved_height);
  assert(!swf_geometry_point(p,&pose,pose.anchor,anchor,&pt));
  assert(pt.x==anchor.x&&pt.y==anchor.y);
  {swf_pose other=pose;other.width=p->canonical_width/2;other.height=p->canonical_height/2;
   assert(!swf_geometry_point(p,&other,(swf_point){0,0},anchor,&pt));
   assert(pt.x==out.left&&pt.y==out.top);}
 }
 for(i=0;i<2;i++){
  const swf_geometry_profile *p=&swf_geometry_approved_1989[i];
  swf_pose pose={0,0,p->canonical_width,p->canonical_height,
                {(int32_t)p->canonical_width/2,(int32_t)p->canonical_height}};
  assert(swf_geometry_valid(p));
  assert(!swf_geometry_pose(p,&pose,anchor,&out));
  assert(out.width==p->approved_width &&out.height==p->approved_height);
 }
 for(i=0;i<54*106;i++)src[i]=0xFFB08050u;
 memset(dst,0,sizeof(dst));
 {swf_pose pose={0,0,54,106,{27,106}};
  assert(swf_geometry_draw(h,&pose,src,54,anchor,dst,200,200,200)==54*106);
  assert(dst[44*200+73]==0xFFB08050u);
  memcpy(before,dst,sizeof(dst));
  memset(dst,0,sizeof(dst));src[0]=0;
  assert(swf_geometry_draw(h,&pose,src,54,(swf_point){0,0},dst,200,200,200)>=0);
  assert(!dst[190*200+190]);
  assert(memcmp(before,dst,sizeof(dst))!=0);
 }
 {swf_geometry_profile p=*h;swf_pose pose={0,0,54,106,{27,106}};
  p.source_year=2012;p.source_percent=100;assert(!swf_geometry_valid(&p));
  p.source_percent=41;p.treatment=SWF_ART_SAVAGE;assert(swf_geometry_valid(&p));
  p.source_year=1989;p.treatment=SWF_ART_NONE;assert(!swf_geometry_valid(&p));
  p.treatment=SWF_ART_TREATMENT_D;assert(swf_geometry_valid(&p));
  p.source_year=2021;p.treatment=SWF_ART_UNREVIEWED;assert(swf_geometry_valid(&p));
  pose.anchor.x=-27;assert(swf_geometry_pose(&p,&pose,(swf_point){INT32_MAX,0},&out)==-1);
 }
 puts("CP448 geometry: 12 approved profiles, anchored sequence mapping, clipping, source gates PASS");
 return 0;
}
