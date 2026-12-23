#include "cap0_runtime.h"
#include <limits.h>
#include <stdint.h>
#include <string.h>

/* Runtime session owns the slots; each binding stores its own CAP0 value copy.
 * This is NOT the franchise registry and not an asset/animation renderer. */
static const cap0_runtime *native_session;
cap0_rt_status cap0_runtime_init(cap0_runtime *r,cap0_rt_binding *storage,
                                size_t capacity,bool preview) {
 if(!r || (capacity && !storage))return CAP0_RT_NULL;
 if(capacity>SIZE_MAX/sizeof(cap0_rt_binding))return CAP0_RT_RANGE;
 r->slots=storage;r->slot_capacity=capacity;r->preview_mode=preview;
 if(capacity)memset(storage,0,capacity*sizeof(*storage));
 return CAP0_RT_OK;
}
const cap0_rt_binding *cap0_runtime_at(const cap0_runtime *r,size_t slot) {
 if(!r||slot>=r->slot_capacity||!r->slots||!r->slots[slot].occupied)return NULL;
 return &r->slots[slot];
}
cap0_rt_status cap0_runtime_bind(cap0_runtime *r,size_t slot,uint32_t config,
                                const cap0_wrestler *w,uint8_t base,uint8_t features) {
 if(!r||!w||!r->slots)return CAP0_RT_NULL;
 if(slot>=r->slot_capacity||slot>UINT_MAX)return CAP0_RT_RANGE;
 if(config==CAP0_ID_NONE||base>=CAP0_STOCK_ROSTER||
    !features||(features&~CAP0_RT_SUPPORTED))return CAP0_RT_INVALID;
 if(r->slots[slot].occupied)return CAP0_RT_OCCUPIED;
 /* Stock defaults stay ROM-accurate; stock slot opt-in must bind its own
  * stock snapshot and original ROM row (never an unrelated clone). */
 if(slot<CAP0_STOCK_ROSTER) {
  if(w->origin!=CAP0_ORIGIN_STOCK||w->id!=slot||
     w->original_slot!=slot||base!=slot)return CAP0_RT_STOCK_GUARD;
 } else if(w->origin==CAP0_ORIGIN_STOCK)return CAP0_RT_STOCK_GUARD;
 if(cap0_validate(w,false)!=CAP0_SUCCESS)return CAP0_RT_INVALID;
 if(!r->preview_mode&&cap0_validate(w,true)!=CAP0_SUCCESS)return CAP0_RT_UNCERTIFIED;
 cap0_rt_binding b;memset(&b,0,sizeof(b));
 b.config_id=config;b.rom_base=base;b.features=features;
 b.occupied=true;b.certified=cap0_validate(w,true)==CAP0_SUCCESS;
 b.wrestler=*w;
 r->slots[slot]=b;
 return CAP0_RT_OK;
}
cap0_rt_status cap0_runtime_unbind(cap0_runtime *r,size_t slot) {
 if(!r||!r->slots)return CAP0_RT_NULL;
 if(slot>=r->slot_capacity)return CAP0_RT_RANGE;
 if(!r->slots[slot].occupied)return CAP0_RT_NOT_FOUND;
 /* Do not retain a stale asset name, move map, or certification. */
 memset(&r->slots[slot],0,sizeof(r->slots[slot]));
 return CAP0_RT_OK;
}
int cap0_runtime_move_override(const cap0_runtime *r,unsigned slot,
                              unsigned off,unsigned *value) {
 if(!value||off>=CAP0_MOVE_SLOTS)return 0;
 const cap0_rt_binding *b=cap0_runtime_at(r,slot);
 if(!b||!(b->features&CAP0_RT_MOVES))return 0;
 *value=b->wrestler.combat.input_to_move[off];return 1;
}
static int scaled(int fallback,unsigned scale,int limit) {
 if(fallback<=0)return fallback;
 uint64_t result=((uint64_t)(unsigned)fallback*scale+500u)/1000u;
 if(result>(uint64_t)limit)result=(unsigned)limit;
 if(result==0)result=1;
 return (int)result;
}
int cap0_runtime_stat_override(const cap0_runtime *r,unsigned slot,
                              const char *name,int fallback,int *value) {
 if(!name||!value)return 0;
 const cap0_rt_binding *b=cap0_runtime_at(r,slot);
 if(!b||!(b->features&CAP0_RT_STATS))return 0;
 if(!strcmp(name,"walk"))
  *value=scaled(fallback,b->wrestler.physique.walk_x_permille,255);
 else if(!strcmp(name,"run"))
  *value=scaled(fallback,b->wrestler.physique.run_permille,255);
 else if(!strcmp(name,"hp"))
  *value=scaled(fallback,b->wrestler.physique.stamina_permille,65535);
 else return 0;
 return 1;
}
int cap0_runtime_base_override(const cap0_runtime *r,unsigned slot,int *value) {
 if(!value||slot<CAP0_STOCK_ROSTER)return 0;
 const cap0_rt_binding *b=cap0_runtime_at(r,slot);
 if(!b)return 0;
 *value=b->rom_base;return 1;
}
void cap0_native_attach(const cap0_runtime *r) {
 /* Preview/unverified profiles cannot be made active in the engine. */
 native_session=(r&&!r->preview_mode)?r:NULL;
}
void cap0_native_detach(void){native_session=NULL;}
int cap0_native_move_override(unsigned slot,unsigned off,unsigned *value) {
 return cap0_runtime_move_override(native_session,slot,off,value);
}
int cap0_native_stat_override(unsigned slot,const char *name,int fallback,int *value) {
 return cap0_runtime_stat_override(native_session,slot,name,fallback,value);
}
int cap0_native_base_override(unsigned slot,int *value) {
 return cap0_runtime_base_override(native_session,slot,value);
}
