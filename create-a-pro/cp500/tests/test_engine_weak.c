/* Tests the protected CP125 snapshot with a declared but unimplemented
 * wf_layer_native function. Optional CP500 linkage must fail closed. */
#include "swf500_engine_bridge.h"
#include "swf500_engine_compat.h"
#include <assert.h>
#include <stdio.h>
eng_scene_id eng_scene_get(void){return ENG_SCENE_MATCH;}
int eng_gs_rumble(void){return 0;}
int main(void){
 swf500_runtime r;swf500_runtime_init(&r);swf500_runtime_enable(&r,1);
 uint8_t dst[4]={1,2,3,4};
 assert(swf500_engine_match_layer_render(&r,NULL,0,dst,sizeof dst)==0);
 assert(dst[0]==1 && dst[3]==4);
 puts("SWF_CP500_WEAK_NATIVE_LAYER_PASS: missing Golden Master native-layer API safely ignored");
 return 0;
}
