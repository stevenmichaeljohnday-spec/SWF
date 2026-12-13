#include "geometry.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
int main(void){
 swf_geo_profile stock,rey,giant;swf_geo_projection orig,small,big;
 swf_geo_pose pose={{-10,100},{10,100},{0,0},{-16,40},{16,40},{0,58},{14,37},48,105};
 assert(swf_geo_profile_from_height(2010,2010,1000,true,&stock)==SWF_GEO_OK);
 assert(swf_geo_project_pose(&pose,&stock,(swf_geo_point){160,210},&orig)==SWF_GEO_OK);
 assert(orig.head.y==110&&orig.foot_l.y==210&&orig.rendered_height_px==105);
 assert(orig.hand_r.x==176&&orig.contact.x==174);
 assert(swf_geo_profile_from_height(1680,2010,700,false,&rey)==SWF_GEO_OK);
 assert(rey.scale_height_permille<1000&&rey.scale_height_permille>850);
 assert(swf_geo_project_pose(&pose,&rey,(swf_geo_point){160,210},&small)==SWF_GEO_OK);
 assert(small.rendered_height_px<105&&small.foot_l.y==210);
 assert(small.head.y>orig.head.y);
 assert(swf_geo_profile_from_height(2240,2010,700,false,&giant)==SWF_GEO_OK);
 assert(swf_geo_project_pose(&pose,&giant,(swf_geo_point){160,210},&big)==SWF_GEO_OK);
 assert(big.rendered_height_px>105&&big.foot_l.y==210);
 assert(swf_geo_profile_from_height(2240,2010,700,true,&stock)==SWF_GEO_OK);
 assert(stock.scale_height_permille==1000&&stock.preserve_stock_pixels);
 stock.scale_height_permille=1010;
 assert(swf_geo_project_pose(&pose,&stock,(swf_geo_point){0,0},&orig)==SWF_GEO_INVALID);
 assert(swf_geo_profile_from_height(999,2010,700,false,&rey)==SWF_GEO_RANGE);
 assert(swf_geo_profile_from_height(1680,2010,1001,false,&rey)==SWF_GEO_RANGE);
 assert(swf_geo_profile_from_height(1680,2010,700,false,NULL)==SWF_GEO_NULL);
 assert(swf_geo_profile_from_height(1680,2010,700,false,&rey)==SWF_GEO_OK);
 rey.ring_depth_permille=800;
 assert(swf_geo_project_pose(&pose,&rey,(swf_geo_point){160,210},&small)==SWF_GEO_OK);
 assert(small.rendered_height_px<95);
 assert(swf_geo_contact_error(&orig,&small,&(int32_t){0},&(int32_t){0})==SWF_GEO_OK);
 assert(swf_geo_project_pose(&pose,&rey,(swf_geo_point){INT_MAX,210},&small)==SWF_GEO_OVERFLOW);
 assert(swf_geo_project_pose(NULL,&rey,(swf_geo_point){0,0},&small)==SWF_GEO_NULL);
 assert(swf_geo_project_pose(&pose,&rey,(swf_geo_point){0,0},NULL)==SWF_GEO_NULL);
 puts("CP392 fixed-point ring/pose geometry: PASS");return 0;
}
