#include "swf506_named_library.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char **argv){
 if(argc!=3)return 2;
 swf506_library *l=swf506_open(argv[1],argv[2]);if(!l){puts("OPEN_FAILED");return 3;}
 if(swf506_count(l)!=846U){swf506_close(l);return 4;}
 swf506_pair p={0};
 if(!swf506_find(l,"animal_sprites","ArmRestrain",&p)||p.candidate!=0U ||p.source_in_frames!=2U ||p.source_counterpart_frames!=3U){swf506_close(l);return 5;}
 unsigned char rgba[140*140*4];
 if(!swf506_frame(l,&p,0,0,rgba,sizeof(rgba))||!swf506_frame(l,&p,1,2,rgba,sizeof(rgba))){swf506_close(l);return 6;}
 if(swf506_find(l,"not_a_wrestler","ArmRestrain",&p)||swf506_find(l,"animal_sprites","ImaginaryMove",&p)){swf506_close(l);return 7;}
 if(swf506_frame(l,&p,9,0,rgba,sizeof(rgba))){swf506_close(l);return 8;}
 swf506_close(l);
 puts("SWF506_NATIVE_SOURCE_NAME_LIBRARY_PASS entries=846 name_lookup=1 source_frame_access=1");return 0;
}
