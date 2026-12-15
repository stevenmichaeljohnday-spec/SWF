#include "cp470_native_ring_bridge.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int calls;
int swf469_render_calibrated_pair(const swf463_catalog *c,
 const swf464_source_actor *a,size_t n,const swf465_plan *p,
 const wf_sa_library *bank,uint32_t ai,uint32_t vi,uint32_t anim,
 uint32_t ord,const char *root,const swf469_pair_geometry *geo,
 uint32_t *pixels,uint32_t w,uint32_t h,uint32_t stride,
 swf469_pair_result *out){
 (void)c;(void)a;(void)n;(void)p;(void)bank;(void)ai;(void)vi;
 (void)anim;(void)ord;(void)root;(void)geo;
 assert(w==stride);assert(w==320||w==512);assert(h==240||h==384);
 calls++;
 if(calls==2)return SWF469_ART_MISSING;
 pixels[0]=0x12345678u;
 out->source_silhouettes_calibrated=1;
 return SWF469_OK;
}
int main(void){
 swf463_catalog catalog={0};swf464_source_actor reviewed={0};
 swf465_plan plan={0};wf_sa_library bank={0};
 static uint32_t fb[512u*384u];
 swf470_ring_request req={0};req.view_width=320;req.view_height=240;
 req.capacity_pixels=512u*384u;
 swf470_ring_result out={0};out.view_width=777;
 assert(swf470_render_ring_overlay(&catalog,&reviewed,1,&plan,&bank,"frames",
    &req,fb,&out)==SWF470_NOT_IN_MATCH);
 assert(calls==0 && out.view_width==777 && fb[0]==0);
 req.live_match=req.ring_scene=req.native_frame_complete=1;
 assert(swf470_render_ring_overlay(&catalog,&reviewed,1,&plan,&bank,"frames",
    &req,fb,&out)==SWF470_OK);
 assert(calls==1 && fb[0]==0x12345678u && out.view_width==320 &&
   out.rendered_on_native_frame && !out.gameplay_certified &&
   !out.artwork.native_combat_enabled);
 fb[0]=0xaabbccdd;out.view_height=777;
 assert(swf470_render_ring_overlay(&catalog,&reviewed,1,&plan,&bank,"frames",
    &req,fb,&out)==SWF470_ART_UNAVAILABLE);
 assert(fb[0]==0xaabbccdd && out.view_height==777);
 req.view_width=512;req.view_height=384;
 assert(swf470_render_ring_overlay(&catalog,&reviewed,1,&plan,&bank,"frames",
    &req,fb,&out)==SWF470_OK);
 assert(out.view_width==512 && out.view_height==384);
 req.capacity_pixels=320;
 assert(swf470_render_ring_overlay(&catalog,&reviewed,1,&plan,&bank,"frames",
    &req,fb,&out)==SWF470_INVALID);
 assert(calls==3);
 puts("CP470 ring view adapter PASS: 320x240, 512x384, fail closed, gameplay OFF");
}
