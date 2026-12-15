#include "swfrm_clip.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>
static int u32(const char *v,uint32_t max,uint32_t*out){
 char*end=NULL;errno=0;unsigned long n=strtoul(v,&end,10);
 if(errno||!v[0]||*end||n>max)return -1;
 *out=(uint32_t)n;return 0;
}
int main(int argc,char **argv){
 if(argc!=5){fprintf(stderr,"usage: swfrm_clip_probe <frames.bin> <actor_id> <sprite_id> <frames>\n");return 2;}
 uint32_t actor=0,sprite=0,frames=0;
 if(u32(argv[2],UINT16_MAX,&actor)||u32(argv[3],UINT32_MAX,&sprite)||
    u32(argv[4],UINT16_MAX,&frames)||frames==0)return 2;
 swfrm_bank bank={0};if(swfrm_open(&bank,argv[1]))return 3;
 swfrm_clip c={.actor_id=(uint16_t)actor,.sprite_id=sprite,.frame_count=(uint16_t)frames};
 int source=swfrm_clip_validate(&bank,&c,0),game=swfrm_clip_validate(&bank,&c,1);
 printf("source=%d gameplay=%d actor=%u sprite=%u frames=%u\n",source,game,actor,sprite,frames);
 swfrm_close(&bank);
 return source==0&&game!=0?0:4;
}
