#include "cp469_calibrated_pair.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int valid_profile(const swf468_profile *p,const char *key){
 if(!p||!key || !memchr(p->canonical_key,0,sizeof(p->canonical_key))||
    strcmp(p->canonical_key,key)||
    p->source_scale_percent!=SWF468_SOURCE_SCALE ||
    !p->standing_height_41||!p->standing_width_41||
    p->target_standing_height<80||p->target_standing_height>140||
    p->native_combat_authorized||p->source_timing_certified||
    (p->stature_status!=SWF468_PROVISIONAL_STATURE&&
     p->stature_status!=SWF468_APPROVED_REFERENCE_STATURE))return 0;
 swf468_request check={0};
 memcpy(check.canonical_key,p->canonical_key,strlen(p->canonical_key)+1u);
 check.billed_inches=p->billed_inches;
 check.base_standing_width_41=p->standing_width_41;
 check.base_standing_height_41=p->standing_height_41;
 check.source_sha256_verified=1;check.reference_pose_measured=1;
 swf468_profile expected={0};
 if(swf468_calibrate(&check,&expected)!=SWF468_OK)return 0;
 if(expected.target_standing_height!=p->target_standing_height||
    expected.stature_status!=p->stature_status||
    expected.approved_reference_width!=p->approved_reference_width||
    expected.geometry_reviewed!=p->geometry_reviewed)return 0;
 swf468_point dst={0};
 return swf468_map_point(p,(swf468_point){0,0},
                       (swf468_point){0,0},(swf468_point){0,0},&dst)==SWF468_OK;
}
int swf469_render_calibrated_pair(
 const swf463_catalog *catalog,const swf464_source_actor *reviewed,
 size_t count,const swf465_plan *plan,const wf_sa_library *bank,
 uint32_t ai,uint32_t vi,uint32_t anim,uint32_t ordinal,
 const char *root,const swf469_pair_geometry *geo,
 uint32_t *pixels,uint32_t width,uint32_t height,uint32_t stride,
 swf469_pair_result *out){
 if(!catalog||!reviewed||!plan||!bank||!root||!*root||!geo||!pixels||!out||
    !width||!height||width>4096||height>4096||stride<width||stride>4096||
    geo->layout.attacker_flip_x>1||geo->layout.victim_flip_x>1||
    geo->layout.victim_on_top>1||
    (size_t)height>SIZE_MAX/sizeof(*pixels)/stride)return SWF469_INVALID;
 swf466_pair_preview pair={0};
 const int pr=swf466_preview_pair(catalog,reviewed,count,plan,bank,
                                  ai,vi,anim,ordinal,&pair);
 if(pr!=SWF466_OK)return pr==SWF466_UNREVIEWED?SWF469_UNREVIEWED:SWF469_SOURCE_MISSING;
 if(!valid_profile(&geo->attacker,pair.attacker.canonical_key)||
    !valid_profile(&geo->victim,pair.victim.canonical_key))return SWF469_UNREVIEWED;
 const wf_sc_scaled_request req[2]={
   {{pair.attacker.source_actor_index,
     pair.attacker.source_frame.original_animation_id,
     pair.attacker.source_frame.sample_ordinal,
     geo->layout.attacker_x,geo->layout.attacker_y,
     geo->layout.attacker_flip_x},
    geo->attacker.target_standing_height,geo->attacker.standing_height_41},
   {{pair.victim.source_actor_index,
     pair.victim.source_frame.original_animation_id,
     pair.victim.source_frame.sample_ordinal,
     geo->layout.victim_x,geo->layout.victim_y,
     geo->layout.victim_flip_x},
    geo->victim.target_standing_height,geo->victim.standing_height_41}
 };
 if(wf_sc_scaled_probe(bank,root,&req[0],width,height)!=WF_SC_OK ||
    wf_sc_scaled_probe(bank,root,&req[1],width,height)!=WF_SC_OK)
   return SWF469_ART_MISSING;
 const size_t n=(size_t)height*stride;
 uint32_t *scratch=malloc(n*sizeof(*scratch));
 if(!scratch)return SWF469_MEMORY;
 memcpy(scratch,pixels,n*sizeof(*scratch));
 wf_sc_draw_result drawn[2]={{0},{0}};
 const unsigned first=geo->layout.victim_on_top?0u:1u;
 const unsigned second=1u-first;
 int result=SWF469_ART_MISSING;
 if(wf_sc_scaled_draw(bank,root,&req[first],scratch,width,height,stride,&drawn[first])!=WF_SC_OK||
    wf_sc_scaled_draw(bank,root,&req[second],scratch,width,height,stride,&drawn[second])!=WF_SC_OK)
    goto finish;
 if(!drawn[0].drawn_pixels||!drawn[1].drawn_pixels||
    memcmp(drawn[0].asset_key,pair.attacker.source_frame.asset_key,16)||
    memcmp(drawn[1].asset_key,pair.victim.source_frame.asset_key,16))goto finish;
 swf469_pair_result ready={0};
 ready.pair.source=pair;
 ready.pair.attacker=drawn[0];ready.pair.victim=drawn[1];
 ready.pair.generated_from_original_source=1;
 ready.source_silhouettes_calibrated=1;
 ready.provisional_stature_present=(uint8_t)(
   geo->attacker.stature_status==SWF468_PROVISIONAL_STATURE||
   geo->victim.stature_status==SWF468_PROVISIONAL_STATURE);
 /* Measured soles, authored contact timing and real in-ring visual audit are
  * still absent, so this preview explicitly CANNOT certify any of them. */
 ready.foot_contact_certified=0;
 ready.native_combat_enabled=0;
 memcpy(pixels,scratch,n*sizeof(*scratch));
 *out=ready;
 result=SWF469_OK;
finish:
 free(scratch);
 return result;
}
