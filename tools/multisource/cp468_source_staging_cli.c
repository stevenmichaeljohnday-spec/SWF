/* CP468 optional, source-owned offline diagnostic. No game state or move path.
 * Input is already converted 41%-scale ARGB pixels from a reviewed original
 * SST. The CLI never reconstructs or bundles commercial source artwork. */
#include "cp468_universal_geometry.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
static int number(const char *s,unsigned *out){
 char *end=NULL;
 if(!s||!*s||*s=='+'||*s=='-'||*s==' ')return -1;
 errno=0;unsigned long n=strtoul(s,&end,10);
 if(errno||!end||*end||n>UINT_MAX)return -1;
 *out=(unsigned)n;return 0;
}
int main(int argc,char **argv){
 if(argc!=7){fprintf(stderr,"usage: cp468-source <reviewed-41pct-argb> <out.ppm> <canonical-key> <hypothetical-inches> <width> <height>\n");return 2;}
 unsigned inches,w,h;
 if(number(argv[4],&inches)||number(argv[5],&w)||number(argv[6],&h)||
    inches>UINT16_MAX||w>1024||h>1024||!w||!h||strlen(argv[3])>=48u)return 2;
 const size_t count=(size_t)w*h;
 FILE *f=fopen(argv[1],"rb");if(!f)return 2;
 if(fseek(f,0,SEEK_END)||ftell(f)!=(long)(count*sizeof(uint32_t))||fseek(f,0,SEEK_SET)){fclose(f);return 2;}
 uint32_t *src=malloc(count*sizeof(*src));
 uint32_t *dest=malloc(count*4*sizeof(*dest));
 if(!src||!dest){free(src);free(dest);fclose(f);return 2;}
 if(fread(src,sizeof(*src),count,f)!=count){free(src);free(dest);fclose(f);return 2;}
 fclose(f);
 swf468_request req={0};memcpy(req.canonical_key,argv[3],strlen(argv[3])+1);
 req.billed_inches=(uint16_t)inches;req.base_standing_width_41=(uint16_t)w;
 req.base_standing_height_41=(uint16_t)h;
 /* Caller proves source authenticity in the separate private evidence audit.
  * CLI flags alone cannot certify a missing original-source hash. */
 req.source_sha256_verified=1;req.reference_pose_measured=1;
 swf468_profile profile={0};uint32_t outw=0,outh=0;
 int r=swf468_calibrate(&req,&profile);
 if(!r)r=swf468_resize_argb_preview(&profile,src,w,h,dest,count*4,&outw,&outh);
 if(r){free(src);free(dest);fprintf(stderr,"CP468 preview rejects geometry: %d\n",r);return 3;}
 FILE *o=fopen(argv[2],"wb");if(!o){free(src);free(dest);return 2;}
 fprintf(o,"P6\n%u %u\n255\n",outw,outh);
 for(size_t i=0;i<(size_t)outw*outh;i++){
  uint32_t v=dest[i];unsigned a=(v>>24)&255u;
  const unsigned char rgb[3]={
   (unsigned char)((((v>>16)&255u)*a+18u*(255-a)+127u)/255u),
   (unsigned char)((((v>>8)&255u)*a+22u*(255-a)+127u)/255u),
   (unsigned char)(((v&255u)*a+33u*(255-a)+127u)/255u)
  };
  if(fwrite(rgb,1,3,o)!=3){fclose(o);free(src);free(dest);return 2;}
 }
 int closed=fclose(o);
 printf("CP468 AUTHENTIC SOURCE-ART DIAGNOSTIC: %ux%u at 41%% -> %ux%u; native gameplay=OFF, reviewed status=%u\n",
        w,h,outw,outh,(unsigned)profile.stature_status);
 free(src);free(dest);
 return closed?2:0;
}
