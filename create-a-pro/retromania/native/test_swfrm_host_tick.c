#include "swfrm_host_tick.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>
#define REQUIRE(x) do{if(!(x)){fprintf(stderr,"CP495 test %d: %s\n",__LINE__,#x);return 1;}}while(0)
typedef struct {unsigned called;int refuse;int alter;} callback_state;
static void native_step(eng_state *s){s->frame++;s->obj[0].hp=(uint16_t)(s->obj[0].hp-1);}
static int observe(const eng_state *before,const eng_state *after,void *p){
 callback_state *v=(callback_state*)p;
 ++v->called;
 if(before->frame+1!=after->frame)return -9;
 if(v->alter)((eng_state*)after)->obj[0].hp=777;/* adversarial callback */
 return v->refuse?1:0;
}
int main(void){
 eng_state state={0};state.obj[0].hp=100;
 swfrm_host_hook hook={0};callback_state ctx={0};
 REQUIRE(swfrm_host_tick(&state,native_step,&hook)==SWFRM_HOST_SKIPPED);
 REQUIRE(state.frame==1&&state.obj[0].hp==99&&hook.engine_ticks==0);
 REQUIRE(swfrm_host_attach(&hook,observe,&ctx,0)==SWFRM_HOST_INVALID);
 REQUIRE(swfrm_host_attach(&hook,observe,&ctx,1)==SWFRM_HOST_OK);
 REQUIRE(swfrm_host_tick(&state,native_step,&hook)==SWFRM_HOST_OK);
 REQUIRE(state.frame==2&&state.obj[0].hp==98&&ctx.called==1);
 ctx.refuse=1;
 REQUIRE(swfrm_host_tick(&state,native_step,&hook)==SWFRM_HOST_REFUSED);
 REQUIRE(state.frame==3&&state.obj[0].hp==97);
 ctx.refuse=0;ctx.alter=1;
 REQUIRE(swfrm_host_tick(&state,native_step,&hook)==SWFRM_HOST_MUTATION_REPAIRED);
 REQUIRE(state.frame==4&&state.obj[0].hp==96);
 REQUIRE(hook.engine_ticks==3&&hook.accepted==1&&hook.refused==2&&hook.rollback_repairs==1);
 REQUIRE(swfrm_host_attach(&hook,NULL,NULL,1)==SWFRM_HOST_OK);
 REQUIRE(swfrm_host_tick(&state,native_step,&hook)==SWFRM_HOST_OK);
 REQUIRE(state.frame==5&&state.obj[0].hp==95&&hook.accepted==1);
 hook.engine_ticks=UINT64_MAX;
 REQUIRE(swfrm_host_tick(&state,native_step,&hook)==SWFRM_HOST_SKIPPED);
 REQUIRE(state.frame==6&&state.obj[0].hp==94&&!hook.enabled);
 REQUIRE(swfrm_host_tick(NULL,native_step,&hook)==SWFRM_HOST_INVALID);
 puts("CP495 PASS real-engine update boundary, opt-in, failure isolation, mutation repair, 64-bit overflow, trace-only");
 return 0;
}
