#include "cp448_geometry.h"
#include <limits.h>
#define G(n,inch,lb,sw,sh,tw,th) {n,1991,inch,lb,sw,sh,tw,th,100,SWF_ART_NONE,1}
const swf_geometry_profile swf_geometry_approved_1991[12]={
 G("Hulk Hogan",79,302,54,106,54,106),
 G("Ultimate Warrior",74,280,54,106,56,99),
 G("Jake Roberts",77,249,57,104,54,103),
 G("Big Boss Man",78,357,53,104,59,105),
 G("Hawk",75,275,54,106,54,101),
 G("Animal",74,300,54,107,57,99),
 G("Sgt. Slaughter",78,305,53,104,56,105),
 G("Mr. Perfect",75,257,48,99,48,101),
 G("Earthquake",79,468,56,106,64,106),
 G("Ted DiBiase",75,260,57,105,55,101),
 G("Smash",74,292,57,104,57,99),
 G("Crush",78,315,57,104,59,105)
};
/* Original recovered 1989 single-pose PNGs are 44x87 and 49x102.
 * Approved output dimensions 54x106 and 56x118. Treatment D is a visual
 * approval marker, not a claim that palette edits are reconstructed. */
const swf_geometry_profile swf_geometry_approved_1989[2]={
 {"Hulk Hogan",1989,79,302,44,87,54,106,100,SWF_ART_TREATMENT_D,1},
 {"Andre",1989,88,520,49,102,56,118,100,SWF_ART_TREATMENT_D,1}
};
static int round_scaled(int64_t v,uint32_t num,uint32_t den,int32_t *out){
 int64_t n;
 if(!den || num>10000u || v< -1000000 || v>1000000) return -1;
 n=v*(int64_t)num;
 if(n>=0)n=(n+(int64_t)den/2)/(int64_t)den;
 else n=-((-n+(int64_t)den/2)/(int64_t)den);
 if(n<INT32_MIN || n>INT32_MAX)return -1;
 *out=(int32_t)n;return 0;
}
int swf_geometry_valid(const swf_geometry_profile *p){
 if(!p || !p->name || !p->name[0] || !p->canonical_width || !p->canonical_height ||
    !p->approved_width || !p->approved_height ||p->canonical_width>4096 ||
    p->canonical_height>4096 ||p->approved_width>4096 ||p->approved_height>4096 ||
    (p->source_percent!=41 && p->source_percent!=100))return 0;
 if(p->source_year==2012 && p->source_percent!=41)return 0;
 if(p->source_year==1989 && p->treatment!=SWF_ART_TREATMENT_D &&
   p->treatment!=SWF_ART_UNREVIEWED)return 0;
 if(p->source_year==2021 && p->treatment!=SWF_ART_UNREVIEWED)return 0;
 return 1;
}
int swf_geometry_point(const swf_geometry_profile *p,const swf_pose *pose,
 swf_point source_point,swf_point dest_anchor,swf_point *out){
 int32_t x,y;
 if(!swf_geometry_valid(p)||!pose||!out || !pose->width || !pose->height ||
    pose->width>8192 ||pose->height>8192)return -1;
 if(round_scaled((int64_t)source_point.x-pose->anchor.x,p->approved_width,
                 p->canonical_width,&x) ||
    round_scaled((int64_t)source_point.y-pose->anchor.y,p->approved_height,
                 p->canonical_height,&y))return -1;
 if((int64_t)dest_anchor.x+x>INT32_MAX ||(int64_t)dest_anchor.x+x<INT32_MIN ||
    (int64_t)dest_anchor.y+y>INT32_MAX ||(int64_t)dest_anchor.y+y<INT32_MIN)return -1;
 out->x=dest_anchor.x+x;out->y=dest_anchor.y+y;return 0;
}
int swf_geometry_pose(const swf_geometry_profile *p,const swf_pose *pose,
 swf_point destination_anchor,swf_transformed_pose *out){
 swf_point corner;uint64_t w,h;
 if(!out || !pose ||swf_geometry_point(p,pose,(swf_point){pose->left,pose->top},
                          destination_anchor,&corner))return -1;
 w=((uint64_t)pose->width*p->approved_width+p->canonical_width/2)/p->canonical_width;
 h=((uint64_t)pose->height*p->approved_height+p->canonical_height/2)/p->canonical_height;
 if(!w||!h||w>8192||h>8192)return -1;
 *out=(swf_transformed_pose){corner.x,corner.y,(uint32_t)w,(uint32_t)h,destination_anchor};
 return 0;
}
int swf_geometry_draw(const swf_geometry_profile *p,const swf_pose *pose,
 const uint32_t *source,size_t src_stride,swf_point dest_anchor,
 uint32_t *canvas,uint32_t cw,uint32_t ch,size_t dst_stride){
 swf_transformed_pose dst;uint32_t x,y;uint32_t drawn=0;
 if(!source || !canvas || !cw || !ch ||cw>16384||ch>16384 || !pose ||
    !src_stride ||src_stride<pose->width||dst_stride<cw ||
    swf_geometry_pose(p,pose,dest_anchor,&dst))return -1;
 /* integer nearest neighbour; cropped writes can never index off-canvas */
 for(y=0;y<dst.height;y++){
  int64_t dy=(int64_t)dst.top+y;uint32_t sy;
  if(dy<0||dy>=ch)continue;
  sy=(uint32_t)(((uint64_t)y*pose->height)/dst.height);
  for(x=0;x<dst.width;x++){
   int64_t dx=(int64_t)dst.left+x;uint32_t sx,px;
   if(dx<0||dx>=cw)continue;
   sx=(uint32_t)(((uint64_t)x*pose->width)/dst.width);
   px=source[(size_t)sy*src_stride+sx];
   if(px>>24){canvas[(size_t)dy*dst_stride+(size_t)dx]=px;drawn++;}
  }
 }
 return (int)drawn;
}
