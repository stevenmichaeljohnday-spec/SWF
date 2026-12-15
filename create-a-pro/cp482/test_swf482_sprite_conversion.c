#include "swf482_sprite_conversion.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
int main(void){
 unsigned char raw[]={255,0,0,255,0,255,0,255,0,0,255,255,255,255,255,255};
 swf477_image atlas={2,2,sizeof(raw),raw},canvas={0},scaled={0};
 swf481_page p={0};p.x=0;p.y=0;p.w=2;p.h=2;p.trim_w=2;p.trim_h=2;
 p.canvas_w=4;p.canvas_h=5;p.offset_x=1;p.offset_y=2;
 assert(!swf482_reconstruct_source(&p,&atlas,&canvas));
 assert(canvas.width==4&&canvas.height==5&&canvas.length==80);
 assert(canvas.rgba[3]==0);
 assert(canvas.rgba[((size_t)2*4+1)*4]==255);
 assert(canvas.rgba[((size_t)3*4+2)*4+2]==255);
 swf482_pose_box bbox={0};assert(!swf482_measure_pose(&canvas,&bbox));
 assert(bbox.left==1&&bbox.top==2&&bbox.width==2&&bbox.height==2&&bbox.opaque_pixels==4);
 assert(!swf482_preview_nearest(&atlas,4,4,&scaled));
 for(int y=0;y<4;y++)for(int x=0;x<4;x++)for(int c=0;c<4;c++)
  assert(scaled.rgba[((size_t)y*4+x)*4+c]==raw[((size_t)(y/2)*2+x/2)*4+c]);
 swf477_image_free(&canvas);swf477_image_free(&scaled);
 p.offset_x=3;assert(swf482_reconstruct_source(&p,&atlas,&canvas)==-1);
 puts("SWF_CP482_SOURCE_RECONSTRUCTION_AND_NEAREST_PASS");return 0;
}
