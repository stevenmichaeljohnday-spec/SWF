/* Original-source pixel verification for the source-neutral Wrestler Factory.
   Never embeds RetroMania files in a build; donor sources provided at runtime. */
#include "swf482_sprite_conversion.h"
#include "swf479_gm_form.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int load(const char *path,unsigned char **p,size_t *n){
 FILE*f=fopen(path,"rb");if(!f)return -1;
 if(fseek(f,0,SEEK_END)){fclose(f);return -1;}
 long len=ftell(f);if(len<16||len>1024L*1024*1024||fseek(f,0,SEEK_SET)){fclose(f);return -1;}
 unsigned char*b=malloc((size_t)len);if(!b){fclose(f);return -1;}
 if(fread(b,1,(size_t)len,f)!=(size_t)len){free(b);fclose(f);return -1;}
 fclose(f);*p=b;*n=(size_t)len;return 0;
}
int main(int argc,char **argv){
 if(argc!=6){fprintf(stderr,"Usage: %s data.win atlas.yytex sprite_name frame_index output.rgba\n",argv[0]);return 2;}
 unsigned char *db=NULL,*texture=NULL;size_t ndb=0,nte=0;
 swf479_directory dir={0};swf481_catalog cat={0};swf477_image atlas={0},canvas={0};
 int rc=1; char *end=NULL;unsigned long requested=strtoul(argv[4],&end,10);
 if(!argv[4][0]||*end!='\0'||requested>UINT32_MAX)return 2;
 if(load(argv[1],&db,&ndb)||load(argv[2],&texture,&nte))goto cleanup;
 if(swf479_parse_form(db,ndb,&dir)||swf481_parse(db,ndb,&dir,&cat)||
    swf477_decode_yytex(texture,nte,&atlas))goto cleanup;
 for(uint32_t i=0;i<cat.nsprites;i++){
  const swf481_sprite *s=&cat.sprites[i];if(strcmp(s->name,argv[3]))continue;
  const swf481_page*p=NULL;if(swf481_get(&cat,i,(uint32_t)requested,&p))goto cleanup;
  if(swf482_reconstruct_source(p,&atlas,&canvas))goto cleanup;
  FILE *out=fopen(argv[5],"wb");if(!out)goto cleanup;
  int ok=fwrite(canvas.rgba,1,canvas.length,out)==canvas.length;
  if(fclose(out))ok=0;
  if(!ok)goto cleanup;
  swf482_pose_box box={0};if(swf482_measure_pose(&canvas,&box))goto cleanup;
  fprintf(stderr,"SWF_CP482_SOURCE_PIXEL_PASS %s %lu: %ux%u bbox=%u,%u,%u,%u tex=%u\n",
    argv[3],requested,canvas.width,canvas.height,box.left,box.top,box.width,box.height,p->texture_id);
  rc=0;break;
 }
cleanup:
 swf477_image_free(&canvas);swf477_image_free(&atlas);
 swf481_free(&cat);swf479_free(&dir);free(db);free(texture);return rc;
}
