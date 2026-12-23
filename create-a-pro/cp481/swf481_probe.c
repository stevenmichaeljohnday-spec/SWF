#include "swf481_retro_map.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
int main(int argc,char **argv){
 if(argc<2||argc>3){fprintf(stderr,"Usage: %s data.win [sprite-prefix]\n",argv[0]);return 2;}
 FILE*f=fopen(argv[1],"rb");if(!f){perror("source");return 2;}
 if(fseek(f,0,SEEK_END)){fclose(f);return 2;}
 long length=ftell(f);if(length<8||length>1024*1024*1024||fseek(f,0,SEEK_SET)){fclose(f);return 2;}
 unsigned char*b=malloc((size_t)length);if(!b){fclose(f);return 2;}
 if(fread(b,1,(size_t)length,f)!=(size_t)length){fclose(f);free(b);return 2;}fclose(f);
 swf479_directory d={0};swf481_catalog c={0};
 int rc=swf479_parse_form(b,(size_t)length,&d);
 if(!rc)rc=swf481_parse(b,(size_t)length,&d,&c);
 if(rc){fprintf(stderr,"Could not resolve source resource tables: %d\n",rc);swf479_free(&d);free(b);return 1;}
 fprintf(stderr,"SPRT=%u TPAG=%u TXTR=%u TGIN=%u frames=%u\n",c.nsprites,c.npages,c.ntextures,c.ngroups,c.nframes);
 puts("sprite_id,sprite_name,ordinal,texture_id,group_name,source_x,source_y,source_w,source_h,offset_x,offset_y,canvas_w,canvas_h");
 for(uint32_t i=0;i<c.nsprites;i++){
  const swf481_sprite*s=&c.sprites[i];if(argc==3&&strncmp(s->name,argv[2],strlen(argv[2])))continue;
  for(uint32_t j=0;j<s->frame_count;j++){
   const swf481_page*p=NULL;const char*g="unassigned";
   if(swf481_get(&c,i,j,&p)){return 3;}
   (void)swf481_get_group(&c,p->texture_id,&g);
   printf("%u,%s,%u,%u,%s,%u,%u,%u,%u,%u,%u,%u,%u\n",i,s->name,j,p->texture_id,g,
      p->x,p->y,p->w,p->h,p->offset_x,p->offset_y,p->canvas_w,p->canvas_h);
  }
 }
 swf481_free(&c);swf479_free(&d);free(b);return 0;
}
