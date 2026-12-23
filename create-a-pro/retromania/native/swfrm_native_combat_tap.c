#include "swfrm_native_combat_tap.h"
#include <limits.h>
#include <string.h>
#ifdef SWFRM_REQUIRE_GOLDEN_ABI
_Static_assert(sizeof(eng_state)==4568u,"CP125 eng_state drift");
_Static_assert(sizeof(eng_obj)==296u,"CP125 eng_obj drift");
_Static_assert(offsetof(eng_state,obj)==36u,"CP125 object offset drift");
_Static_assert(offsetof(eng_obj,state)==32u,"CP125 state offset drift");
_Static_assert(offsetof(eng_obj,frame)==36u,"CP125 frame offset drift");
_Static_assert(offsetof(eng_obj,hp)==90u,"CP125 HP offset drift");
#endif
static int push(swfrm_native_change_batch *b,const eng_obj *after,
 int slot,uint16_t kind,int32_t old_value,int32_t new_value){
 if(old_value==new_value)return 0;
 if(b->count>=SWFRM_NATIVE_BATCH_MAX)return -1;
 swfrm_native_change *c=&b->changes[b->count++];
 *c=(swfrm_native_change){.frame=b->frame,.kind=kind,.slot=(uint16_t)slot,
  .old_value=old_value,.new_value=new_value,.native_wrestler=after->wrestler,
  .opponent_slot=after->opp,.partner_slot=after->partner,
  .state=after->state,.move_id=after->move_id,.react_id=after->react_id};
 return 0;
}
int swfrm_native_changes(const eng_state *before,const eng_state *after,
 swfrm_native_change_batch *out){
 if(!before||!after||!out||before->frame==INT64_MAX||
  after->frame!=before->frame+1)return SWFRM_TAP_INVALID;
 swfrm_native_change_batch result={.frame=after->frame};
 for(int slot=0;slot<ENG_MAX_OBJS;slot++){
  const eng_obj *b=&before->obj[slot],*a=&after->obj[slot];
#define OBSERVE(kind,old_field,new_field) \
  if(push(&result,a,slot,(kind),(int32_t)(old_field),(int32_t)(new_field)))return SWFRM_TAP_OVERFLOW
  OBSERVE(SWFRM_NATIVE_ACTIVE,b->active,a->active);
  OBSERVE(SWFRM_NATIVE_WRESTLER,b->wrestler,a->wrestler);
  OBSERVE(SWFRM_NATIVE_STATE,b->state,a->state);
  OBSERVE(SWFRM_NATIVE_MOVE,b->move_id,a->move_id);
  OBSERVE(SWFRM_NATIVE_REACTION,b->react_id,a->react_id);
  OBSERVE(SWFRM_NATIVE_HEALTH,b->hp,a->hp);
  OBSERVE(SWFRM_NATIVE_PENDING_DAMAGE,b->dmg,a->dmg);
  OBSERVE(SWFRM_NATIVE_GRAPPLE,b->partner,a->partner);
  OBSERVE(SWFRM_NATIVE_OPPONENT,b->opp,a->opp);
  OBSERVE(SWFRM_NATIVE_PIN,b->pinning,a->pinning);
  OBSERVE(SWFRM_NATIVE_ELIMINATION,(b->st_flags&SF_ELIMINATED)!=0,
                                    (a->st_flags&SF_ELIMINATED)!=0);
  OBSERVE(SWFRM_NATIVE_RESULT,b->result,a->result);
#undef OBSERVE
 }
 *out=result;return SWFRM_TAP_OK;
}
int swfrm_native_tap_open(swfrm_native_tap *tap,const char *csv_path){
 if(!tap||!csv_path||!csv_path[0])return SWFRM_TAP_INVALID;
 FILE *file=fopen(csv_path,"w");if(!file)return SWFRM_TAP_IO;
 if(fputs("frame,slot,kind,old,new,wrestler,opponent,partner,state,move,reaction\n",file)<0){
  fclose(file);return SWFRM_TAP_IO;
 }
 swfrm_native_tap initial={.csv=file,.enabled=1};*tap=initial;
 return SWFRM_TAP_OK;
}
int swfrm_native_tap_observe(const eng_state *before,const eng_state *after,void *context){
 swfrm_native_tap *tap=(swfrm_native_tap *)context;
 if(!tap||!tap->enabled||!tap->csv||tap->failed||
    tap->frames==UINT64_MAX)return SWFRM_TAP_INVALID;
 swfrm_native_change_batch batch={0};
 int rc=swfrm_native_changes(before,after,&batch);if(rc)return rc;
 if(tap->changes>UINT64_MAX-batch.count){tap->failed=1;return SWFRM_TAP_OVERFLOW;}
 for(size_t i=0;i<batch.count;i++){
  const swfrm_native_change *c=&batch.changes[i];
  if(fprintf(tap->csv,"%lld,%u,%u,%d,%d,%d,%d,%d,%u,%u,%u\n",
     (long long)c->frame,(unsigned)c->slot,(unsigned)c->kind,
     c->old_value,c->new_value,c->native_wrestler,
     c->opponent_slot,c->partner_slot,(unsigned)c->state,
     (unsigned)c->move_id,(unsigned)c->react_id)<0){tap->failed=1;return SWFRM_TAP_IO;}
  tap->kind_counts[c->kind]++;
 }
 tap->frames++;tap->changes+=batch.count;
 return SWFRM_TAP_OK;
}
int swfrm_native_tap_close(swfrm_native_tap *tap){
 if(!tap||!tap->csv)return SWFRM_TAP_INVALID;
 int failed=tap->failed;
 if(fclose(tap->csv))failed=1;
 tap->csv=NULL;tap->enabled=0;
 return failed?SWFRM_TAP_IO:SWFRM_TAP_OK;
}
