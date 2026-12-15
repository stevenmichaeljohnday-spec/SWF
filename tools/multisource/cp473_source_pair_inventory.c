#include "cp473_source_pair_inventory.h"
#include <string.h>
int swf473_inventory_source_pair(const wf_sa_library *bank,uint32_t attacker,
 uint32_t victim,uint32_t animation,swf473_source_pair_inventory *out){
 if(!bank||!out||!bank->actor||!bank->clip||!bank->sprite||
    !bank->sprites_per_actor||attacker==victim||attacker>=bank->actors||
    victim>=bank->actors||animation>=bank->clips)return SWF473_SA_BAD;
 const wf_sa_clip *clip=&bank->clip[animation];
 if(clip->id!=animation||!clip->frame_count||clip->frame_count>WF_SA_MAX_FRAME)
   return SWF473_SA_BAD;
 const int32_t partner=clip->source_opponent_id;
 if(partner<0||(uint32_t)partner>=bank->clips)return SWF473_SA_NO_PAIR;
 if(bank->clip[partner].frame_count!=clip->frame_count||
    bank->clip[partner].id!=(uint32_t)partner)return SWF473_SA_NO_PAIR;
 swf473_source_pair_inventory result={0};
 result.attacker_actor=attacker;result.victim_actor=victim;
 result.source_animation=animation;result.linked_victim_animation=(uint32_t)partner;
 result.total_ordinals=clip->frame_count;
 for(uint32_t i=0;i<clip->frame_count;i++){
  wf_sa_sample a={0},v={0};
  const int status=wf_sa_pair_at(bank,attacker,animation,victim,i,&a,&v);
  if(status==WF_SA_PLACEHOLDER){result.placeholder_ordinals++;continue;}
  if(status!=WF_SA_OK){result.missing_ordinals++;continue;}
  if(a.original_animation_id!=animation||v.original_animation_id!=(uint32_t)partner||
     a.sample_ordinal!=i||v.sample_ordinal!=i||!a.width41||!v.width41||
     !a.height41||!v.height41||strlen(a.asset_key)!=16||
     strlen(v.asset_key)!=16){result.missing_ordinals++;continue;}
  result.drawable_paired_ordinals++;
 }
 result.bank_structurally_valid=(uint8_t)(!result.missing_ordinals&&
   !result.placeholder_ordinals&&result.drawable_paired_ordinals==result.total_ordinals);
 /* Proving metadata shape cannot authenticate file bytes or native timing. */
 *out=result;return SWF473_SA_OK;
}
