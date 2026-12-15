#include "swfrm_host_tick.h"
#include <string.h>
#include <limits.h>
int swfrm_host_attach(swfrm_host_hook *h,swfrm_host_observer cb,
                      void *context,int opt_in){
 if(!h||!opt_in)return SWFRM_HOST_INVALID;
 swfrm_host_hook clean={0};
 clean.enabled=1;clean.observer=cb;clean.context=context;
 *h=clean;return SWFRM_HOST_OK;
}
int swfrm_host_tick(eng_state *st,void (*native_update)(eng_state *),
                    swfrm_host_hook *hook){
 if(!st||!native_update)return SWFRM_HOST_INVALID;
 if(!hook||!hook->enabled){native_update(st);return SWFRM_HOST_SKIPPED;}
 if(hook->engine_ticks==UINT64_MAX){
  /* Telemetry overflow must NEVER prevent native gameplay progression. */
  hook->enabled=0;native_update(st);return SWFRM_HOST_SKIPPED;
 }
 eng_state before=*st;
 native_update(st);
 /* No callback installed means real-engine trace-only instrumentation. */
 if(!hook->observer){hook->engine_ticks++;hook->accepted++;return SWFRM_HOST_OK;}
 const eng_state after=*st;
 int rc=hook->observer(&before,st,hook->context);
 int repaired=memcmp(&after,st,sizeof after)!=0;
 if(repaired){*st=after;hook->rollback_repairs++;}
 hook->engine_ticks++;
 if(rc||repaired){hook->refused++;return repaired?SWFRM_HOST_MUTATION_REPAIRED:SWFRM_HOST_REFUSED;}
 hook->accepted++;return SWFRM_HOST_OK;
}
