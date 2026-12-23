#include "wf_bulk_gate.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#define CAP 23339u
int main(void) {
 wf_bulk_asset *a=calloc(CAP,sizeof(*a));
 assert(a);
 for(size_t i=0;i<CAP;i++) {
  a[i]=(wf_bulk_asset){1u+(i/1000u),10000u+i,0u,WF_BULK_2012,
      1u+(i%13u),WF_BULK_ART,41u,20u,30u};
 }
 assert(wf_bulk_validate(a,CAP)==0);
 assert(wf_bulk_count(a,CAP,WF_BULK_2012,0)==CAP);
 assert(wf_bulk_count(a,CAP,WF_BULK_RETROMANIA,0)==0);
 assert(wf_bulk_native_ready(&a[0])==0);
 a[1]=a[0];
 assert(wf_bulk_validate(a,CAP)==-6);
 a[1].asset_key=10001;
 assert(wf_bulk_validate(a,CAP)==0);
 a[0].scale=100;
 assert(wf_bulk_validate(a,CAP)==-3);
 a[0].scale=41;
 a[0].native_move=0x2c;
 assert(wf_bulk_validate(a,CAP)==-2);
 a[0].evidence|=WF_BULK_MOVE_MAPPED|WF_BULK_NATIVE_TEST|
     WF_BULK_NATIVE_VISUAL|WF_BULK_TIMING|WF_BULK_COMPLETE_SET;
 assert(wf_bulk_validate(a,CAP)==0);
 /* Synthetic test for gate logic: NOT evidence that 2012 is truly playable. */
 assert(wf_bulk_native_ready(&a[0])==1);
 a[0].scale=1;
 assert(wf_bulk_native_ready(&a[0])==0);
 assert(wf_bulk_validate(NULL,0)==-1);
 free(a);
 puts("PASS CP442 23,339-asset synthetic bulk stress, source-scale and readiness gates");
 return 0;
}
