#include "swfrm_host_live_adapter.h"
#include <limits.h>
static int cp494_live_observer(const eng_state *before,const eng_state *after,
 void *context){
 swfrm_host_live_adapter *a=(swfrm_host_live_adapter*)context;
 if(!a||!a->bridge||a->attempts==UINT64_MAX||a->refused==UINT64_MAX||
    a->accepted==UINT64_MAX)return -1;
 a->attempts++;
 int rc=swfrm_live_bridge_observe(a->bridge,before,after,
   NULL,0,a->rgba,a->rgba_bytes,a->diagnostics,
   a->diagnostic_capacity,a->observation);
 if(rc==SWFRM_LIVE_OK)a->accepted++;
 else a->refused++;
 return rc;
}
int swfrm_host_live_attach(swfrm_host_hook *host,swfrm_host_live_adapter *a,
 swfrm_live_bridge *bridge,uint8_t *rgba,size_t rgba_bytes,
 swfrm_stage_diagnostics *diag,size_t diag_cap,
 swfrm_live_observation *observation,int opt_in){
 if(!opt_in||!host||!a||!bridge||!bridge->enabled||
  !bridge->shadow.coordinator.bank||bridge->count==0||
  bridge->count>SWFRM_COORD_MAX_ACTORS||!rgba||
  rgba_bytes!=(size_t)SWFRM_STAGE_W*SWFRM_STAGE_H*4||!diag||
  diag_cap<bridge->count||!observation)return SWFRM_HOST_INVALID;
 swfrm_host_live_adapter candidate={.bridge=bridge,.rgba=rgba,
  .rgba_bytes=rgba_bytes,.diagnostics=diag,.diagnostic_capacity=diag_cap,
  .observation=observation};
 *a=candidate;
 return swfrm_host_attach(host,cp494_live_observer,a,1);
}
