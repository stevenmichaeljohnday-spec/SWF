#include "cp512_anchors.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
static int parse(const char *s,int lo,int hi,int *out){char *e;errno=0;long v=strtol(s,&e,10);if(errno||e==s||*e||v<lo||v>hi)return 0;*out=(int)v;return 1;}
int main(int argc,char **argv){int cx,cy,hx,hy,flip;if(argc!=6||!parse(argv[1],0,1920,&cx)||!parse(argv[2],0,1792,&cy)||!parse(argv[3],-128,127,&hx)||!parse(argv[4],-128,127,&hy)||!parse(argv[5],0,1,&flip)){fputs("usage: projection cam_x cam_y offset_x offset_y facing_flip\n",stderr);return 2;}printf("{\"schema\":2,\"camera\":[%d,%d],\"offset\":[%d,%d],\"flip\":%d,\"anchors\":[",cx,cy,hx,hy,flip);int first=1;for(int k=0;k<3;k++)for(unsigned i=0;i<(k==2?2:6);i++){anchor a;int16_t sx,sy;if(!swf_anchor(k,i,&a))return 1;swf_project(a.x*65536,a.y*65536,a.z*65536,cx,cy,flip?-hx:hx,hy,&sx,&sy);printf("%s{\"kind\":%d,\"index\":%u,\"world\":[%d,%d,%d],\"native_origin\":[%d,%d],\"unwrapped_y_down_origin\":[%d,%d]}",first?"":",",k,i,a.x,a.y,a.z,sx,sy,sx,256-sy);first=0;}puts("]}");return 0;}
