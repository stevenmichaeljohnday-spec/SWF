#include "wf_bulk_gate.h"
#include <stdlib.h>
#include <stdint.h>

static int source_valid(unsigned source) {
 return source==WF_BULK_SUPERSTARS || source==WF_BULK_2012 || source==WF_BULK_RETROMANIA;
}
int wf_bulk_native_ready(const wf_bulk_asset *r) {
 const unsigned required=WF_BULK_ART|WF_BULK_MOVE_MAPPED|WF_BULK_NATIVE_TEST|
                         WF_BULK_NATIVE_VISUAL|WF_BULK_TIMING|WF_BULK_COMPLETE_SET;
 if(!r || !source_valid(r->source) || !r->actor_key || !r->asset_key ||
    !r->native_move || !r->width || !r->height ||
    (r->source==WF_BULK_2012 && r->scale!=41) ||
    (r->source==WF_BULK_SUPERSTARS && r->scale!=100) ||
    (r->evidence & required)!=required) return 0;
 return 1;
}
typedef struct { uint16_t source; uint64_t actor,asset; } wf_key;
static int wf_key_compare(const void *a,const void *b) {
 const wf_key *x=a,*y=b;
 if(x->source!=y->source) return x->source<y->source ? -1:1;
 if(x->actor!=y->actor) return x->actor<y->actor ? -1:1;
 if(x->asset!=y->asset) return x->asset<y->asset ? -1:1;
 return 0;
}
int wf_bulk_validate(const wf_bulk_asset *r,size_t n) {
 if(!r || !n) return -1;
 for(size_t i=0;i<n;i++) {
  const wf_bulk_asset *a=&r[i];
  if(!source_valid(a->source) || a->family==0 || a->family>13 ||
     !a->actor_key || !a->asset_key ||
     (a->evidence & ~(WF_BULK_NAME|WF_BULK_ART|WF_BULK_NATIVE_PACK|
        WF_BULK_MOVE_MAPPED|WF_BULK_NATIVE_TEST|WF_BULK_NATIVE_VISUAL|
        WF_BULK_TIMING|WF_BULK_COMPLETE_SET)) ||
     !(a->evidence & (WF_BULK_NAME|WF_BULK_ART)) ||
     (!!a->native_move != !!(a->evidence & WF_BULK_MOVE_MAPPED))) return -2;
  if(a->evidence & WF_BULK_ART) {
   if(!a->width || !a->height ||
      (a->source==WF_BULK_2012 && a->scale!=41) ||
      (a->source==WF_BULK_SUPERSTARS && a->scale!=100) ||
      (a->source==WF_BULK_RETROMANIA && a->scale==0)) return -3;
  } else if(a->width || a->height || a->scale ||
            (a->evidence & WF_BULK_NATIVE_PACK)) return -4;
  if(a->evidence & WF_BULK_NATIVE_PACK && !(a->evidence & WF_BULK_ART)) return -5;
 }
 if(n>SIZE_MAX/sizeof(wf_key)) return -1;
 wf_key *keys=malloc(n*sizeof(wf_key));
 if(!keys) return -7;
 for(size_t i=0;i<n;i++)
  keys[i]=(wf_key){r[i].source,r[i].actor_key,r[i].asset_key};
 qsort(keys,n,sizeof(*keys),wf_key_compare);
 int outcome=0;
 for(size_t i=1;i<n;i++)
  if(wf_key_compare(&keys[i-1],&keys[i])==0) { outcome=-6; break; }
 free(keys);
 return outcome;
}
size_t wf_bulk_count(const wf_bulk_asset *r,size_t n,unsigned source,unsigned family) {
 if(!r) return 0;
 size_t matched=0;
 for(size_t i=0;i<n;i++)
  if((!source || r[i].source==source) && (!family || r[i].family==family))
   matched++;
 return matched;
}
