#include "../src/swf509_authored_rate.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
int main(void){
 uint32_t f=777U;
 swf509_sprite_rate half={10U,30.0,0U};
 for(uint64_t t=0;t<20;t++){int s=swf509_sample_default(&half,t,60.0,&f);assert(s==0);assert(f==(uint32_t)(t/2));}
 assert(swf509_sample_default(&half,20,60.0,&f)==1);
 swf509_sprite_rate one={10U,1.0,1U};
 for(uint64_t t=0;t<10;t++){assert(swf509_sample_default(&one,t,60.0,&f)==0);assert(f==t);}
 assert(swf509_sample_default(&one,10,60.0,&f)==1);
 swf509_sprite_rate paused={2U,0.0,0U};
 assert(swf509_sample_default(&paused,UINT64_MAX,60.0,&f)==0&&f==0);
 assert(swf509_sample_default(&half,0,0,&f)==-1);
 assert(swf509_sample_default(&half,0,NAN,&f)==-1);
 assert(swf509_sample_default(0,0,60,&f)==-1);
 assert(swf509_sample_default(&half,0,60,0)==-1);
 half.speed_type=2;assert(swf509_sample_default(&half,0,60,&f)==-1);
 half.speed_type=0;half.source_speed=-1;assert(swf509_sample_default(&half,0,60,&f)==-1);
 half.source_speed=NAN;assert(swf509_sample_default(&half,0,60,&f)==-1);
 half.source_speed=INFINITY;assert(swf509_sample_default(&half,0,60,&f)==-1);
 half.source_speed=30.0;half.frame_count=0;assert(swf509_sample_default(&half,0,60,&f)==-1);
 one.frame_count=10; assert(swf509_sample_default(&one,UINT64_MAX,60,&f)==1);
 puts("SWF509_NATIVE_AUTHORED_RATE_PASS");return 0;
}
