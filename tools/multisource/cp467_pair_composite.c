#include "cp467_pair_composite.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* IMPORTANT: source metadata is an annotation, never an authority to alter
 * hitboxes, frame cadence, damage or native 1991 move state. */
int swf467_composite_pair(const swf463_catalog *catalog,
 const swf464_source_actor *reviewed,size_t count,const swf465_plan *plan,
 const wf_sa_library *bank,uint32_t attacker_index,uint32_t victim_index,
 uint32_t animation,uint32_t ordinal,const char *root,
 const swf467_layout *layout,uint32_t *pixels,
 uint32_t width,uint32_t height,uint32_t stride,
 swf467_draw_pair_result *out){
 if(!catalog||!reviewed||!plan||!bank||!root||!root[0]||!layout||!pixels||!out||
    !width||!height||width>4096u||height>4096u||stride<width||stride>4096u||
    layout->attacker_flip_x>1u||layout->victim_flip_x>1u||
    layout->victim_on_top>1u)return SWF467_BAD;
 if((size_t)stride>SIZE_MAX/sizeof(uint32_t)/height)return SWF467_BAD;
 swf466_pair_preview source={0};
 int rc=swf466_preview_pair(catalog,reviewed,count,plan,bank,attacker_index,
                           victim_index,animation,ordinal,&source);
 if(rc!=SWF466_OK)return rc==SWF466_UNREVIEWED?SWF467_NOT_REVIEWED:SWF467_SOURCE_ABSENT;
 if(source.contact_damage_enabled||source.independent_native_gameplay_enabled||
    source.source_timing_certified)return SWF467_NOT_REVIEWED;
 wf_sc_draw_request req[2]={
   {source.attacker.source_actor_index,source.attacker.source_frame.original_animation_id,
    source.attacker.source_frame.sample_ordinal,layout->attacker_x,layout->attacker_y,layout->attacker_flip_x},
   {source.victim.source_actor_index,source.victim.source_frame.original_animation_id,
    source.victim.source_frame.sample_ordinal,layout->victim_x,layout->victim_y,layout->victim_flip_x}
 };
 /* Neither sprite can be missing, clipped away, blank or wrong-sized. */
 if(wf_sc_probe(bank,root,&req[0],width,height)!=WF_SC_OK||
    wf_sc_probe(bank,root,&req[1],width,height)!=WF_SC_OK)
    return SWF467_RENDER_ABSENT;
 const size_t count_pixels=(size_t)stride*height;
 uint32_t *scratch=malloc(count_pixels*sizeof(*scratch));
 if(!scratch)return SWF467_MEMORY;
 memcpy(scratch,pixels,count_pixels*sizeof(*scratch));
 wf_sc_draw_result drawn[2]={{0},{0}};
 const unsigned first=layout->victim_on_top?0u:1u,second=1u-first;
 int result=SWF467_RENDER_ABSENT;
 if(wf_sc_draw(bank,root,&req[first],scratch,width,height,stride,&drawn[first])!=WF_SC_OK||
    wf_sc_draw(bank,root,&req[second],scratch,width,height,stride,&drawn[second])!=WF_SC_OK)
    goto finish;
 if(!drawn[0].drawn_pixels||!drawn[1].drawn_pixels||
    memcmp(drawn[0].asset_key,source.attacker.source_frame.asset_key,16)||
    memcmp(drawn[1].asset_key,source.victim.source_frame.asset_key,16)||
    drawn[0].width!=source.attacker.source_frame.width41||
    drawn[0].height!=source.attacker.source_frame.height41||
    drawn[1].width!=source.victim.source_frame.width41||
    drawn[1].height!=source.victim.source_frame.height41)goto finish;
 swf467_draw_pair_result ready={0};
 ready.source=source;ready.attacker=drawn[0];ready.victim=drawn[1];
 ready.generated_from_original_source=1;
 /* Intentionally zero in both structs, even on successful pixel draw. */
 memcpy(pixels,scratch,count_pixels*sizeof(*scratch));
 *out=ready;result=SWF467_OK;
finish:
 free(scratch);
 return result;
}
