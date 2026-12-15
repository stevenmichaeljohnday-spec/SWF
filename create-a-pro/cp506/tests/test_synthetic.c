#include "swf506_named_library.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
int main(int argc,char **argv){
 if(argc!=3)return 2;
 swf506_library *l=swf506_open(argv[1],argv[2]);
 if(!l)return 3;
 swf506_pair p={0};uint8_t pixels[140U*140U*4U];
 int ok=swf506_count(l)==1U && swf506_find(l,"synthetic","Example",&p)
    && p.candidate==0U && p.source_in_sprite==100U && p.source_counterpart_sprite==101U
    && p.source_in_frames==2U && p.source_counterpart_frames==2U
    && swf506_frame(l,&p,0U,1U,pixels,sizeof(pixels))
    && swf506_frame(l,&p,1U,0U,pixels,sizeof(pixels))
    && !swf506_frame(l,&p,1U,2U,pixels,sizeof(pixels))
    && !swf506_find(l,"missing","Example",&p);
 swf506_close(l);
 if(!ok)return 4;
 puts("SWF506_SYNTHETIC_LOOKUP_PASS lookup=1 frame_access=1 invalid_rejected=1");return 0;
}
