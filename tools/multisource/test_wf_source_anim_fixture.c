#include "wf_source_anim_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
int main(int argc,char **argv){
 if(argc!=2)return 2;
 wf_sa_library l={0};
 assert(wf_sa_load(argv[1],&l)==WF_SA_OK);
 assert(l.actors==2&&l.clips==4&&l.sprites_per_actor==4);
 assert(wf_sa_source_binding_count(&l)==12);
 assert(wf_sa_drawable_binding_count(&l)==10);
 assert(wf_sa_drawable_actor_clip_count(&l)==6);
 wf_sa_sample a={0},b={0};
 assert(wf_sa_sample_at(&l,0,0,0,&a)==WF_SA_OK);
 assert(a.actor_index==0&&a.original_animation_id==0&&a.scaled_x==-8);
 assert(wf_sa_pair_at(&l,0,1,1,0,&a,&b)==WF_SA_OK);
 assert(strcmp(a.actor_name,b.actor_name)!=0);
 assert(wf_sa_pair_at(&l,0,1,1,1,&a,&b)==WF_SA_PLACEHOLDER);
 assert(wf_sa_pair_at(&l,0,3,1,0,&a,&b)==WF_SA_EXTERNAL_OPPONENT);
 uint32_t native=111;
 assert(wf_sa_native_move_id(&l,1,&native)==WF_SA_NO_NATIVE_MAPPING&&native==0);
 assert(wf_sa_sample_at(&l,7,0,0,&a)==WF_SA_MISSING);
 wf_sa_destroy(&l);
 puts("PASS CP443 synthetic native animation selection and placeholder refusal");
 return 0;
}
