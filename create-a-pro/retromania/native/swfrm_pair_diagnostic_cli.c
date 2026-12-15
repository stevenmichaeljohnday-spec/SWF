#include "swfrm_pair_diagnostic.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
static int parse(const char *text,long min,long max,long *out){
    char *end=NULL;errno=0;
    if(!text||!text[0])return -1;
    long n=strtol(text,&end,10);
    if(errno||*end||n<min||n>max)return -1;
    *out=n;return 0;
}
int main(int argc,char **argv){
    if(argc!=31){
       fprintf(stderr,"usage: cp487 SOURCE_INDEX OUT_RGBA ORDINAL PAIR_FRAME_COUNT \
ACTOR_A_ID SPRITE_A_ID A_ORD A_SHEET A_BBOX_X A_BBOX_Y A_BBOX_W A_BBOX_H A_TARGET_W A_TARGET_H A_FOOT_X A_FOOT_Y A_Z \
ACTOR_B_ID SPRITE_B_ID B_ORD B_SHEET B_BBOX_X B_BBOX_Y B_BBOX_W B_BBOX_H B_TARGET_W B_TARGET_H B_FOOT_X B_FOOT_Y B_Z\n");
       return 2;
    }
    long ordinal=0,count=0;
    if(parse(argv[3],0,UINT16_MAX,&ordinal)||parse(argv[4],1,UINT16_MAX,&count))return 2;
    swfrm_stage_actor a[2]={{0}};
    for(int i=0;i<2;i++){
       long v[12];int off=5+13*i;
       const long mins[12]={0,0,0,0,0,1,1,1,1,INT16_MIN,INT16_MIN,INT16_MIN};
       const long maxs[12]={UINT16_MAX,UINT32_MAX,UINT16_MAX,UINT16_MAX,UINT16_MAX,
         UINT16_MAX,UINT16_MAX,UINT16_MAX,UINT16_MAX,INT16_MAX,INT16_MAX,INT16_MAX};
       for(int j=0;j<12;j++){
         int pos=off+j+(j>=3);
         if(parse(argv[pos],mins[j],maxs[j],&v[j]))return 2;
       }
       a[i].actor_id=(uint16_t)v[0];a[i].sprite_id=(uint32_t)v[1];
       a[i].frame_ordinal=(uint16_t)v[2];a[i].original_sheet_png=argv[off+3];
       a[i].geometry=(swfrm_geometry_profile){140,140,(uint16_t)v[3],(uint16_t)v[4],
         (uint16_t)v[5],(uint16_t)v[6],(uint16_t)v[7],(uint16_t)v[8],1};
       a[i].foot_x=(int16_t)v[9];a[i].foot_y=(int16_t)v[10];
       a[i].z_order=(int16_t)v[11];a[i].geometry_approved=1;
    }
    swfrm_bank bank={0};if(swfrm_open(&bank,argv[1]))return 3;
    swfrm_pair p={0};
    p.attacker=(swfrm_clip){.actor_id=a[0].actor_id,.sprite_id=a[0].sprite_id,
       .frame_count=(uint16_t)count};
    p.receiver=(swfrm_clip){.actor_id=a[1].actor_id,.sprite_id=a[1].sprite_id,
       .frame_count=(uint16_t)count};
    p.source_name_correspondence=1; /* caller must use audited source-role manifest */
    size_t bytes=(size_t)SWFRM_STAGE_W*SWFRM_STAGE_H*4u;
    uint8_t *rendered=malloc(bytes),*background=malloc(bytes);
    if(!rendered||!background){free(rendered);free(background);swfrm_close(&bank);return 4;}
    /* The same explicit neutral diagnostic background as CP486; not an arena. */
    for(uint32_t y=0;y<SWFRM_STAGE_H;y++)for(uint32_t x=0;x<SWFRM_STAGE_W;x++){
       size_t offset=((size_t)y*SWFRM_STAGE_W+x)*4u;
       background[offset]=(uint8_t)(y>=190?39:21);
       background[offset+1]=(uint8_t)(y>=190?42:24);
       background[offset+2]=(uint8_t)(y>=190?46:30);
       background[offset+3]=255;
    }
    swfrm_pair_diagnostic ev={0};
    int status=swfrm_pair_diagnostic_frame(&bank,&p,(uint16_t)ordinal,a,background,bytes,
        rendered,bytes,&ev);
    free(background);
    if(status){fprintf(stderr,"source diagnostic refused: %d\n",status);
       free(rendered);swfrm_close(&bank);return 5;}
    FILE *f=fopen(argv[2],"wb");if(!f){free(rendered);swfrm_close(&bank);return 6;}
    int okay=fwrite(rendered,1,bytes,f)==bytes;
    if(fclose(f))okay=0;
    if(okay){
      const swfrm_silhouette_measure *m=&ev.silhouette;
      printf("{\"source_ordinal\":%u,\"source_ordinal_verified\":true,"
        "\"source_timing_verified\":false,\"contact_verified\":false,"
        "\"gameplay_authorized\":false,\"overlap_is_hit\":false,"
        "\"source_pixels_a\":%u,\"source_pixels_b\":%u,\"overlap_pixels\":%u,"
        "\"aabb_a\":[%u,%u,%u,%u],\"aabb_b\":[%u,%u,%u,%u],"
        "\"horizontal_bbox_gap\":%u,\"vertical_bbox_gap\":%u,"
        "\"composited_a\":%u,\"composited_b\":%u}\n",
        ev.ordinal,m->source_pixels_a,m->source_pixels_b,m->overlap_pixels,
        m->min_x_a,m->min_y_a,m->max_x_a,m->max_y_a,
        m->min_x_b,m->min_y_b,m->max_x_b,m->max_y_b,
        m->horizontal_bbox_gap,m->vertical_bbox_gap,
        ev.stage[0].composited_pixels,ev.stage[1].composited_pixels);
    }
    free(rendered);swfrm_close(&bank);return okay?0:7;
}
