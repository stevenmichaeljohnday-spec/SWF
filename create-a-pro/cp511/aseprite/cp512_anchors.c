#include <stdint.h>
#include "cp512_anchors.h"
static const anchor posts[]={{0x1dc,0x193,0x140},{0x314,0x193,0x140},{0x1bd,0x120,0x140},{0x338,0x120,0x140},{0x278,0x160,0x140},{0x3c8,0x160,0x140}};
static const anchor perches[]={{0x1e4,0x190,0x180},{0x310,0x190,0x180},{0x1d0,0x118,0x180},{0x31c,0x118,0x180},{0x268,0x158,0x180},{0x3d8,0x158,0x180}};
static const anchor apron[]={{0x1c8,0x192,0x140},{0x34c,0x120,0x140}};
int swf_anchor(int kind,unsigned index,anchor *out){if(!out)return 0; if(kind==0&&index<6)*out=posts[index];else if(kind==1&&index<6)*out=perches[index];else if(kind==2&&index<2)*out=apron[index];else return 0;return 1;}
void swf_project(int32_t x,int32_t y,int32_t z,int cx,int cy,int hx,int hy,int16_t *sx,int16_t *sy){*sx=(int16_t)((x>>16)-cx+hx);*sy=(int16_t)((y>>16)+(z>>16)-cy+hy);}
int swf_corner_anchor(unsigned c,int perch,int offset,anchor *out){ if(c>9 || !swf_anchor(perch?1:0,c>=8?c-4:c&3,out))return 0; if(offset)out->x+=(c&1)?24:-24; return 1;}
