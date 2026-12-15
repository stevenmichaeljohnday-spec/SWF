#include "cp459_verified_move_router.h"
#include <assert.h>
#include <stdio.h>
static swf459_route fixture(unsigned i){
 swf459_route r={0};
 r.performer_id=(uint64_t)1000+i;
 r.config_id=2000+i;r.native_package_id=44+i;
 r.source_library_id=1989;
 r.source_provenance_reviewed=r.geometry_reviewed=1;
 r.move.source_actor_id=1+i;
 r.move.source_animation_id=10+i;
 r.move.native_event_id=100+i;
 r.move.active_frame_count=20;
 r.move.phase_frames[0]=0;r.move.phase_frames[1]=5;
 r.move.phase_frames[2]=8;r.move.phase_frames[3]=12;r.move.phase_frames[4]=18;
 r.move.verified_mapping=r.move.verified_attack_art=r.move.verified_victim_art=1;
 return r;
}
int main(void){
 swf459_registry r={0};
 for(unsigned i=0;i<8;i++){
  swf459_route item=fixture(i);
  assert(swf459_route_add(&r,&item)==SWF459_OK);
 }
 assert(r.count==8);
 for(unsigned i=0;i<8;i++){
  swf459_route item=fixture(i);swf459_playback p={0};
  assert(swf459_start(&r,item.performer_id,item.config_id,
    item.native_package_id,item.move.native_event_id,&p)==SWF459_OK);
  unsigned contacts=0;
  for(unsigned f=0;f<20;f++){
   swf_move_sample s={0};
   assert(swf459_tick(&p,&s)==SWF459_OK&&s.frame==f);
   contacts+=s.contact_now;
   if(f==5)assert(s.phase==SWF_ACT_CONTACT);
   if(f==18)assert(s.phase==SWF_ACT_COMPLETE);
  }
  assert(contacts==1&&p.contact_emitted&&!p.active);
  swf_move_sample sentinel={.frame=12345};
  assert(swf459_tick(&p,&sentinel)==SWF459_FINISHED&&sentinel.frame==12345);
  assert(swf459_start(&r,item.performer_id,item.config_id,
    item.native_package_id,999,&p)==SWF459_UNMAPPED);
 }
 swf459_route a=fixture(0),broken=a;
 assert(swf459_route_add(&r,&a)==SWF459_DUPLICATE);
 broken.config_id=9999;broken.performer_id=20000;
 assert(swf459_route_add(&r,&broken)==SWF459_DUPLICATE);
 broken=a;broken.config_id=9999;broken.native_package_id=150;
 assert(swf459_route_add(&r,&broken)==SWF459_OK);
 broken=a;broken.config_id=8888;broken.native_package_id=200;
 broken.source_provenance_reviewed=0;
 assert(swf459_route_add(&r,&broken)==SWF459_UNVERIFIED);
 broken=a;broken.config_id=8888;broken.native_package_id=200;
 broken.move.verified_victim_art=0;
 assert(swf459_route_add(&r,&broken)==SWF459_UNVERIFIED);
 broken=a;broken.config_id=8888;broken.native_package_id=0;
 assert(swf459_route_add(&r,&broken)==SWF459_INVALID);
 broken=a;broken.config_id=8888;broken.native_package_id=200;
 broken.move.active_frame_count=0;
 assert(swf459_route_add(&r,&broken)==SWF459_INVALID);
 swf459_playback sentinel={.performer_id=99999};
 assert(swf459_start(&r,a.performer_id,a.config_id,50,a.move.native_event_id,
   &sentinel)==SWF459_UNMAPPED&&sentinel.performer_id==99999);
 puts("CP459: eight independent routes, one contact per move, identity/coverage gates PASS");
 return 0;
}
