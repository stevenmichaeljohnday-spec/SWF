#include "wf89_packet_track.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void packet(uint16_t *p,int x,int y,unsigned tile,unsigned bank){
 unsigned xx=(256u-(unsigned)(x+16))&511u,yy=(256u-(unsigned)(y+16))&511u;
 p[0]=(uint16_t)(yy&255u);
 p[1]=(uint16_t)(1u|(bank<<4)|((yy>>6)&4u)|((xx>>5)&8u));
 p[2]=(uint16_t)((tile>>8)&63u);
 p[3]=(uint16_t)(tile&255u);
 p[4]=(uint16_t)(xx&255u);
}
int main(void){
 wf89_tracker t;wf89_tracker_init(&t);
 uint16_t ram[WF89_RAM_WORDS]={0};
 wf89_packet_observation out[WF89_TRACK_CAP];
 size_t n=0;
 packet(ram,30,60,42,3);packet(ram+5,180,60,55,4);
 assert(!wf89_tracker_frame(&t,ram,WF89_RAM_WORDS,out,WF89_TRACK_CAP,&n));
 assert(n==2&&out[0].track_id==1&&out[1].track_id==2&&!out[0].owner_verified);
 packet(ram,34,62,42,3);packet(ram+5,176,62,55,4);
 assert(!wf89_tracker_frame(&t,ram,WF89_RAM_WORDS,out,WF89_TRACK_CAP,&n));
 assert(n==2&&out[0].track_id==1&&out[1].track_id==2);
 packet(ram,180,60,42,3);
 assert(!wf89_tracker_frame(&t,ram,WF89_RAM_WORDS,out,WF89_TRACK_CAP,&n));
 assert(out[0].track_id==3&&out[1].track_id==2);
 wf89_tracker before=t;
 assert(wf89_tracker_frame(&t,ram,WF89_RAM_WORDS,out,1,&n)==-1);
 assert(memcmp(&before,&t,sizeof(t))==0);
 assert(wf89_tracker_frame(&t,ram,WF89_RAM_WORDS,out,WF89_TRACK_CAP,&n)==0);
 puts("CP427_PACKET_TRACK_PASS");
 return 0;
}
