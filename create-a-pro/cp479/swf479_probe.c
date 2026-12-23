#include "swf479_gm_form.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define MAX_READ (1024u*1024u*1024u)
int main(int argc,char **argv){
 if(argc!=2){fprintf(stderr,"Usage: %s file.data.win\n",argv[0]);return 2;}
 FILE *f=fopen(argv[1],"rb");if(!f){perror("open");return 2;}
 if(fseek(f,0,SEEK_END)){fclose(f);return 2;}
 long n=ftell(f);if(n<8||(unsigned long)n>MAX_READ||fseek(f,0,SEEK_SET)){fclose(f);return 2;}
 uint8_t *data=malloc((size_t)n);if(!data){fclose(f);return 2;}
 if(fread(data,1,(size_t)n,f)!=(size_t)n){free(data);fclose(f);return 2;}
 fclose(f);swf479_directory d={0};int rc=swf479_parse_form(data,(size_t)n,&d);free(data);
 if(rc){fprintf(stderr,"CP479 invalid/unrecognized GameMaker FORM structure (%d)\n",rc);return 1;}
 printf("CP479 read-only GameMaker FORM, chunks=%u, sprite-directory=%s\n",d.count,swf479_has_sprite_directory(&d)?"present":"incomplete");
 for(uint32_t i=0;i<d.count;i++)printf("%s\t%llu\t%u\n",d.chunks[i].tag,(unsigned long long)d.chunks[i].offset,d.chunks[i].length);
 swf479_free(&d);return 0;
}
