/* Exact pixel decoder: CP477, write straight RGBA for image verification. */
#include "swf477_yytex.h"
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){
 if(argc!=3){fprintf(stderr,"Usage: %s image.yytex output.rgba\n",argv[0]);return 2;}
 FILE*f=fopen(argv[1],"rb");if(!f)return 2;
 if(fseek(f,0,SEEK_END)){fclose(f);return 2;}long n=ftell(f);
 if(n<16||n>64*1024*1024||fseek(f,0,SEEK_SET)){fclose(f);return 2;}
 unsigned char*b=malloc((size_t)n);if(!b){fclose(f);return 2;}
 if(fread(b,1,(size_t)n,f)!=(size_t)n){free(b);fclose(f);return 2;}fclose(f);
 swf477_image img={0};int rc=swf477_decode_yytex(b,(size_t)n,&img);free(b);
 if(rc)return 1;
 f=fopen(argv[2],"wb");if(!f){swf477_image_free(&img);return 2;}
 if(fwrite(img.rgba,1,img.length,f)!=img.length){fclose(f);swf477_image_free(&img);return 2;}
 fclose(f);fprintf(stderr,"%ux%u decoded exact RGBA\n",img.width,img.height);
 swf477_image_free(&img);return 0;
}
