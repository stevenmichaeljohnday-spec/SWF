#include "swf500_engine_bridge.h"
#include "swf500_engine_compat.h"
#include <assert.h>
#include <stdio.h>
static int native,rumble;
static eng_scene_id scene=ENG_SCENE_MATCH;
int wf_layer_native(void){return native;}
eng_scene_id eng_scene_get(void){return scene;}
int eng_gs_rumble(void){return rumble;}
int main(void){
 swf500_runtime r;swf500_runtime_init(&r);
 uint8_t frame[4]={12,23,34,45};
 assert(swf500_engine_match_layer_render(&r,NULL,0,frame,4)==0);
 swf500_runtime_enable(&r,1);
 assert(swf500_engine_match_layer_render(&r,NULL,0,frame,4)==0);
 native=1;scene=ENG_SCENE_CHARSELECT;
 assert(swf500_engine_match_layer_render(&r,NULL,0,frame,4)==0);
 scene=ENG_SCENE_MATCH;rumble=1;
 assert(swf500_engine_match_layer_render(&r,NULL,0,frame,4)==0);
 rumble=0;
 /* absent data fails rather than touching protected engine output */
 assert(swf500_engine_match_layer_render(&r,NULL,0,frame,4)==-1);
 assert(frame[0]==12);
 puts("SWF_CP500_ENGINE_BOUNDARY_PASS: default-off, arcade/port/menus and rumble fail-closed");return 0;
}
