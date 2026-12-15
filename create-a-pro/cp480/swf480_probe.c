
#include "swf480_sprite_map.h"
#include <stdio.h>
#include <stdlib.h>
#define MAX_FILE (1024UL*1024UL*1024UL)
int main(int argc,char **argv){
 if(argc!=2){fprintf(stderr,"Usage: %s source-data.win\n",argv[0]);return 2;}
 FILE *f=fopen(argv[1],"rb");if(!f){perror("open");return 2;}
 if(fseek(f,0,SEEK_END)){fclose(f);return 2;}
 long n=ftell(f);if(n<=0||(unsigned long)n>MAX_FILE||fseek(f,0,SEEK_SET)){fclose(f);return 2;}
 unsigned char *buffer=malloc((size_t)n);if(!buffer){fclose(f);return 2;}
 if(fread(buffer,1,(size_t)n,f)!=(size_t)n){free(buffer);fclose(f);return 2;}
 fclose(f);swf479_directory chunks={0};swf480_map map={0};
 int status=swf479_parse_form(buffer,(size_t)n,&chunks);
 if(!status)status=swf480_parse_legacy(buffer,(size_t)n,&chunks,&map);
 if(status){fprintf(stderr,"SPRT/TPAG unresolved: %d; no mapping exported.\n",status);
  swf479_free(&chunks);free(buffer);return 1;}
 printf("{\"layout\":\"legacy-only\",\"retromania_verified\":false,\"sprites\":[");
 for(uint32_t i=0;i<map.sprite_count;i++){
  swf480_sprite*s=&map.sprites[i];
  printf("%s{\"id\":%u,\"name\":\"%s\",\"width\":%u,\"height\":%u,\"frames\":[",i?",":"",i,s->name,s->width,s->height);
  for(uint32_t k=0;k<s->frame_count;k++){
   const swf480_tpag*p=NULL;if(swf480_frame_page(&map,i,k,&p)){swf480_map_free(&map);swf479_free(&chunks);free(buffer);return 1;}
   printf("%s{\"ordinal\":%u,\"page\":%d,\"x\":%u,\"y\":%u,\"w\":%u,\"h\":%u}",k?",":"",k,(int)p->page_id,p->source_x,p->source_y,p->source_w,p->source_h);
  }
  printf("]}");
 }
 puts("]}");swf480_map_free(&map);swf479_free(&chunks);free(buffer);return 0;
}
