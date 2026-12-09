#include "swf_native_animation.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 unsigned p=0;
 assert(swf_native_animation_pose(12,0x0c,0,&p)==1&&p==241);
 assert(swf_native_animation_pose(12,0x0c,1,&p)==1&&p==242);
 assert(swf_native_animation_pose(7,0x0c,0,&p)==0);
 assert(swf_native_animation_pose(12,0x24,0,&p)==0);
 assert(swf_native_animation_pose(64,0x0c,0,&p)==-1);
 assert(swf_native_animation_pose(12,0x0c,0,NULL)==-1);
 puts("CP353 native donor animation routing PASS");
 return 0;
}
