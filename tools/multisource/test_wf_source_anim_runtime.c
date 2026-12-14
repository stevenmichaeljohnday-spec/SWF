#include "wf_source_anim_runtime.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

int main(int argc,char **argv) {
 if(argc!=2){fputs("usage: test_wf_source_anim_runtime source_animations.bin\n",stderr);return 2;}
 wf_sa_library lib={0};
 assert(wf_sa_load(argv[1],&lib)==WF_SA_OK);
 assert(lib.actors==38 && lib.clips==269 && lib.sprites_per_actor==1093);
 assert(wf_sa_source_binding_count(&lib)==101422u);
 int savage=wf_sa_actor_index(&lib,"Randy Savage");
 int animal=wf_sa_actor_index(&lib,"Animal");
 int hawk=wf_sa_actor_index(&lib,"Hawk");
 assert(savage>=0 && animal>=0 && hawk>=0 && savage!=animal && animal!=hawk);
 wf_sa_sample original={0},victim={0};
 assert(wf_sa_sample_at(&lib,(uint32_t)savage,0,0,&original)==WF_SA_OK);
 assert(original.original_animation_id==0 && original.source_sprite_id==0);
 assert(strlen(original.asset_key)==16 && original.width41>0 && original.height41>0);
 assert(wf_sa_sample_at(&lib,(uint32_t)animal,0,0,&victim)==WF_SA_OK);
 assert(strcmp(original.asset_key,victim.asset_key)!=0); /* never borrow actor sprite */
 wf_sa_sample a,b;
 assert(wf_sa_pair_at(&lib,(uint32_t)savage,11,(uint32_t)animal,0,&a,&b)==WF_SA_OK);
 assert(a.original_animation_id==11 && b.original_animation_id==12);
 assert(strcmp(a.asset_key,b.asset_key)!=0);
 assert(wf_sa_pair_at(&lib,(uint32_t)savage,189,(uint32_t)animal,0,&a,&b)==WF_SA_EXTERNAL_OPPONENT);
 assert(wf_sa_pair_at(&lib,(uint32_t)savage,0,(uint32_t)animal,0,&a,&b)==WF_SA_MISSING);
 assert(wf_sa_sample_at(&lib,(uint32_t)savage,0,1,&a)==WF_SA_MISSING);
 assert(wf_sa_pair_at(&lib,(uint32_t)savage,11,(uint32_t)savage,0,&a,&b)==WF_SA_BAD);
 uint32_t native=999;
 assert(wf_sa_native_move_id(&lib,11,&native)==WF_SA_NO_NATIVE_MAPPING && native==0);
 uint64_t samples=0,drawables=0,placeholders=0,pairs=0,rejected_pairs=0;
 for(uint32_t actor=0;actor<lib.actors;actor++) {
  for(uint32_t anim=0;anim<lib.clips;anim++) {
   for(uint32_t ord=0;ord<lib.clip[anim].frame_count;ord++) {
    wf_sa_sample sample={0};
    int code=wf_sa_sample_at(&lib,actor,anim,ord,&sample);
    assert(code==WF_SA_OK||code==WF_SA_PLACEHOLDER);
    if(code==WF_SA_OK)drawables++;else placeholders++;
    assert(sample.actor_index==actor && sample.original_animation_id==anim);
    assert(sample.asset_key[0] && sample.width41 && sample.height41);
    samples++;
   }
  }
 }
 for(uint32_t anim=0;anim<lib.clips;anim++) {
  int32_t opp=lib.clip[anim].source_opponent_id;
  if(opp>=0 && opp<(int32_t)lib.clips) {
   uint32_t common=lib.clip[anim].frame_count<lib.clip[opp].frame_count?
      lib.clip[anim].frame_count:lib.clip[opp].frame_count;
   for(uint32_t frame=0;frame<common;frame++) {
    int result=wf_sa_pair_at(&lib,(uint32_t)savage,anim,(uint32_t)animal,frame,&a,&b);
    assert(result==WF_SA_OK||result==WF_SA_PLACEHOLDER);
    if(result==WF_SA_OK)pairs++;else rejected_pairs++;
   }
  }
 }
 assert(samples==101422u && drawables==60667u && placeholders==40755u && pairs>0 && rejected_pairs>0);
 assert(wf_sa_drawable_binding_count(&lib)==drawables);
 assert(wf_sa_drawable_actor_clip_count(&lib)==6607u);
 printf("PASS CP443 38 actors, %llu author frame positions (%llu genuine + %llu placeholder), %llu complete actor clips, %llu genuine source-paired poses\n",
        (unsigned long long)samples,(unsigned long long)drawables,(unsigned long long)placeholders,
        (unsigned long long)wf_sa_drawable_actor_clip_count(&lib),(unsigned long long)pairs);
 wf_sa_destroy(&lib);
 return 0;
}
