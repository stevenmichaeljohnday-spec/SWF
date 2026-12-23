#include "cap0_match_ids.h"
#include <limits.h>
#include <string.h>
static const cap0_match_session *native_session;
cap0_match_result cap0_match_init(cap0_match_session *s,cap0_match_actor *storage,size_t n) {
 if(!s||(!storage&&n))return CAP0_MATCH_NULL;
 if(n>UINT32_MAX||n>SIZE_MAX/sizeof(cap0_match_actor))return CAP0_MATCH_RANGE;
 s->actors=storage;s->capacity=n;s->count=0;
 if(n)memset(storage,0,n*sizeof(*storage));
 return CAP0_MATCH_OK;
}
cap0_match_result cap0_match_bind(cap0_match_session *s,size_t actor,uint64_t performer,
 uint32_t config,uint32_t pkg,cap0_match_ticket *out) {
 if(!s||(!s->actors&&s->capacity))return CAP0_MATCH_NULL;
 if(actor>=s->capacity)return CAP0_MATCH_RANGE;
 if(performer==CAP0_MATCH_NO_PERFORMER||config==CAP0_MATCH_NO_CONFIG||
    config<CAP0_MATCH_STOCK_COUNT||pkg<CAP0_MATCH_STOCK_COUNT||pkg>INT_MAX)
  return CAP0_MATCH_INVALID;
 cap0_match_actor *a=&s->actors[actor];
 if(a->occupied)return CAP0_MATCH_OCCUPIED;
 /* Different configurations may never alias mutable package state. */
 for(size_t i=0;i<s->capacity;i++)if(s->actors[i].occupied) {
  const cap0_match_actor *other=&s->actors[i];
  if ((other->package_id==pkg && other->config_id!=config) ||
      (other->config_id==config &&
       (other->performer_id!=performer || other->package_id!=pkg)))
   return CAP0_MATCH_ALIAS;
 }
 uint32_t gen=a->generation+1u;
 if(!gen)gen=1;
 *a=(cap0_match_actor){.performer_id=performer,.config_id=config,
                        .package_id=pkg,.generation=gen,.occupied=true};
 s->count++;
 if(out)*out=(cap0_match_ticket){.actor=(uint32_t)actor,.generation=gen};
 return CAP0_MATCH_OK;
}
const cap0_match_actor *cap0_match_get(const cap0_match_session *s,cap0_match_ticket key) {
 if(!s||!s->actors||key.actor>=s->capacity||!key.generation)return NULL;
 const cap0_match_actor *a=&s->actors[key.actor];
 return a->occupied&&a->generation==key.generation?a:NULL;
}
cap0_match_result cap0_match_unbind(cap0_match_session *s,cap0_match_ticket key) {
 if(!s||!s->actors)return CAP0_MATCH_NULL;
 if(key.actor>=s->capacity)return CAP0_MATCH_RANGE;
 cap0_match_actor *a=&s->actors[key.actor];
 if(!a->occupied)return CAP0_MATCH_NOT_FOUND;
 if(!key.generation||a->generation!=key.generation)return CAP0_MATCH_STALE;
 uint32_t gen=a->generation;
 memset(a,0,sizeof(*a));a->generation=gen;
 s->count--;return CAP0_MATCH_OK;
}
int cap0_match_resolve(const cap0_match_session *s,size_t actor,int legacy) {
 if(!s||!s->actors||actor>=s->capacity)return legacy;
 const cap0_match_actor *a=&s->actors[actor];
 return a->occupied?(int)a->package_id:legacy;
}
size_t cap0_match_count(const cap0_match_session *s){return s?s->count:0;}
void cap0_match_end(cap0_match_session *s) {
 if(!s||!s->actors)return;
 for(size_t i=0;i<s->capacity;i++){
  cap0_match_actor *a=&s->actors[i];
  uint32_t gen=a->generation;
  memset(a,0,sizeof(*a));a->generation=gen;
 }
 s->count=0;
}
void cap0_native_match_attach(const cap0_match_session *s){native_session=s;}
void cap0_native_match_detach(void){native_session=NULL;}
int cap0_native_actor_resolve(unsigned actor,int original_wrestler_id) {
 return cap0_match_resolve(native_session,actor,original_wrestler_id);
}
