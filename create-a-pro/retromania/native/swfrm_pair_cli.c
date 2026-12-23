#include "swfrm_pair.h"
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <stdint.h>
static int parse(const char *s,unsigned long limit,uint32_t *v){
 char *end=NULL;errno=0;
 unsigned long n=strtoul(s,&end,10);
 if(errno||!s[0]||*end||n>limit)return -1;
 *v=(uint32_t)n;return 0;
}
int main(int argc,char **argv){
 if(argc!=8){fprintf(stderr,"usage: swfrm_pair_cli SOURCE_INDEX ACTOR_A SPRITE_A ACTOR_B SPRITE_B FRAME_COUNT ORDINAL\n");return 2;}
 uint32_t a_id,a_sprite,b_id,b_sprite,count,ordinal;
 if(parse(argv[2],UINT16_MAX,&a_id)||parse(argv[3],UINT32_MAX,&a_sprite)||
    parse(argv[4],UINT16_MAX,&b_id)||parse(argv[5],UINT32_MAX,&b_sprite)||
    parse(argv[6],UINT16_MAX,&count)||parse(argv[7],UINT16_MAX,&ordinal))return 2;
 swfrm_bank bank={0};if(swfrm_open(&bank,argv[1]))return 3;
 swfrm_pair p={0};
 p.attacker=(swfrm_clip){.actor_id=(uint16_t)a_id,.sprite_id=a_sprite,.frame_count=(uint16_t)count};
 p.receiver=(swfrm_clip){.actor_id=(uint16_t)b_id,.sprite_id=b_sprite,.frame_count=(uint16_t)count};
 p.source_name_correspondence=1; /* Only invoke with audited source-name candidate rows. */
 uint16_t a=0,b=0;
 int pass=swfrm_pair_preview_at_ordinal(&bank,&p,(uint16_t)ordinal,&a,&b)==0;
 int forbidden=swfrm_pair_gameplay_validate(&bank,&p)!=0;
 if(pass&&forbidden)printf("{\"source_preview\":true,\"actor_a_ordinal\":%u,\"actor_b_ordinal\":%u,\"gameplay_authorized\":false}\n",a,b);
 swfrm_close(&bank);return pass&&forbidden?0:4;
}
