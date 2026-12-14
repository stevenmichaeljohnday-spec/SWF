#include "wf89_packet_track.h"
#include <limits.h>
#include <string.h>

void wf89_tracker_init(wf89_tracker *t) {
    if (t) { memset(t,0,sizeof(*t)); t->next_id=1; }
}
int wf89_tracker_frame(wf89_tracker *t,const uint16_t *ram,size_t words,
                       wf89_packet_observation *out,size_t cap,size_t *out_count) {
    if(out_count)*out_count=0;
    if(!t||!ram||words!=WF89_RAM_WORDS||!out||cap<WF89_TRACK_CAP||!out_count||
       t->next_id==0||t->frame_index==UINT32_MAX)return -1;
    wf89_tracker next=*t;
    for(size_t j=0;j<next.count;j++)next.active[j].matched=0;
    size_t n=0;
    for(size_t p=0;p+5<=words;p+=5){
        wf89_sprite s;
        if(wf89_sprite_decode(ram+p,0,&s)!=WF89_VIDEO_OK)return -1;
        if(!s.enabled)continue;
        if(n>=WF89_TRACK_CAP||s.x<INT16_MIN||s.x>INT16_MAX||
           s.y<INT16_MIN||s.y>INT16_MAX)return -1;
        size_t best=WF89_TRACK_CAP;
        unsigned bestcost=UINT_MAX;
        for(size_t j=0;j<next.count;j++){
            wf89_packet_track *old=&next.active[j];
            if(old->matched||old->tile!=s.tile||old->bank!=s.bank||old->chain!=s.chain)continue;
            int dx=old->x-s.x,dy=old->y-s.y;
            unsigned distance=(unsigned)(dx<0?-dx:dx)+(unsigned)(dy<0?-dy:dy);
            if(distance>32)continue;
            unsigned cost=distance*4u+(old->packet_index==p/5?0u:1u);
            if(cost<bestcost){bestcost=cost;best=j;}
        }
        wf89_packet_track obs={0};
        if(best!=WF89_TRACK_CAP){
            obs=next.active[best];next.active[best].matched=1;
            if(obs.age<UINT16_MAX)obs.age++;
        }else{
            if(next.next_id==UINT32_MAX)return -1;
            obs.track_id=next.next_id++;obs.age=1;
        }
        obs.packet_index=(uint16_t)(p/5);obs.tile=s.tile;obs.bank=s.bank;
        obs.chain=s.chain;obs.flipx=s.flipx;obs.flipy=s.flipy;
        obs.x=(int16_t)s.x;obs.y=(int16_t)s.y;
        obs.owner_verified=0;obs.matched=1;
        out[n++]=(wf89_packet_observation){obs.track_id,obs.packet_index,
            obs.tile,obs.bank,obs.chain,obs.x,obs.y,0};
    }
    wf89_packet_track current[WF89_TRACK_CAP];
    for(size_t i=0;i<n;i++){
        const wf89_packet_observation *o=&out[i];
        current[i]=(wf89_packet_track){.track_id=o->track_id,
            .packet_index=o->packet_index,.tile=o->tile,.bank=o->bank,
            .chain=o->chain,.x=o->x,.y=o->y,.age=1,.matched=1,
            .owner_verified=0};
    }
    memset(t->active,0,sizeof(t->active));
    memcpy(t->active,current,n*sizeof(current[0]));
    t->count=n;t->next_id=next.next_id;t->frame_index++;
    *out_count=n;return 0;
}
