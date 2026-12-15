#include "swf477_frame.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
int main(void){
 uint8_t raw[4*3*4]={0};for(unsigned i=0;i<sizeof raw;i++)raw[i]=(uint8_t)i;
 swf477_image atlas={4,3,sizeof raw,raw};
 swf476_profile ratio={2,2,4,6};
 swf476_frame pose={2,2,{1,2},{1,1},{2,0},{0,0,2,2}};
 swf477_frame result={0};
 assert(swf477_import_frame(&atlas,1,1,&ratio,&pose,&result)==0);
 assert(result.source_pixels.width==2&&result.source_pixels.height==2);
 assert(result.target_geometry.width==4&&result.target_geometry.height==6);
 assert(result.target_geometry.foot.x==2&&result.target_geometry.foot.y==6);
 assert(!memcmp(result.source_pixels.rgba,raw+((1*4+1)*4),8));
 assert(!memcmp(result.source_pixels.rgba+8,raw+((2*4+1)*4),8));
 swf477_frame_free(&result);
 pose.width=9;result.target_geometry.width=1234;
 assert(swf477_import_frame(&atlas,1,1,&ratio,&pose,&result)<0);
 assert(result.target_geometry.width==1234);
 puts("CP477 frame crop-to-geometry adapter tests PASS");return 0;
}
