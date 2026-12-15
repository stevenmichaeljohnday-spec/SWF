#include "swfrm_native.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
int main(int argc,char **argv){
    if(argc!=8){fprintf(stderr,"usage: swfrm_probe <bank> <actor_id> <sprite_id> <ordinal> <sheet_png> <rgba_output> <expected_frame_size>\n");return 2;}
    char *end=NULL;
    errno=0;unsigned long a=strtoul(argv[2],&end,10);if(errno||*end||a>65535)return 2;
    errno=0;unsigned long s=strtoul(argv[3],&end,10);if(errno||*end||s>UINT32_MAX)return 2;
    errno=0;unsigned long o=strtoul(argv[4],&end,10);if(errno||*end||o>65535)return 2;
    errno=0;unsigned long n=strtoul(argv[7],&end,10);if(errno||*end||!n)return 2;
    swfrm_bank b={0};if(swfrm_open(&b,argv[1])!=0)return 3;
    const swfrm_frame *f=swfrm_find(&b,(uint16_t)a,(uint32_t)s,(uint16_t)o);
    if(!f){swfrm_close(&b);return 4;}
    unsigned char *pixels=NULL;size_t length=0;
    int r=swfrm_compose_png(argv[5],f,&pixels,&length);
    if(r||length!=n){fprintf(stderr,"Compose mismatch: %d / %zu vs %lu\n",r,length,n);free(pixels);swfrm_close(&b);return 5;}
    FILE *dest=fopen(argv[6],"wb");if(!dest){free(pixels);swfrm_close(&b);return 6;}
    r=fwrite(pixels,1,length,dest)==length?0:7;
    fclose(dest);free(pixels);swfrm_close(&b);return r;
}
