#include "swf477_yytex.h"
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <limits.h>
int main(int argc,char **argv){
 if(argc!=2){fprintf(stderr,"Usage: %s source.yytex\n",argv[0]);return 2;}
 FILE *f=fopen(argv[1],"rb");if(!f){perror("open");return 2;}
 if(fseek(f,0,SEEK_END)){fclose(f);return 2;}
 long length=ftell(f);if(length<16||length>INT_MAX||fseek(f,0,SEEK_SET)){fclose(f);return 2;}
 uint8_t *bytes=malloc((size_t)length);if(!bytes){fclose(f);return 2;}
 if(fread(bytes,1,(size_t)length,f)!=(size_t)length){free(bytes);fclose(f);return 2;}
 fclose(f);swf477_image frame={0};int rc=swf477_decode_yytex(bytes,(size_t)length,&frame);free(bytes);
 if(rc){fprintf(stderr,"YYTEX REJECTED: invalid or unsupported format\n");return 1;}
 printf("CP477 VERIFIED YYTEX: %ux%u, rgba_bytes=%zu, fnv64=%016" PRIx64 "\n",
 frame.width,frame.height,frame.length,swf477_fnv64(frame.rgba,frame.length));
 swf477_image_free(&frame);return 0;
}
