#include "engine.h"  /* Protected CP125 header or test-only CI projection. */
#include "swf511_registry.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
_Static_assert(ENG_MAX_OBJS >= SWF511_MAX_NATIVE_SLOTS,
    "CP511 four-port routing cannot fit in this native engine ABI");
int main(void) {
    eng_state *actual=(eng_state *)calloc(1u,sizeof(*actual));
    eng_state *before=(eng_state *)calloc(1u,sizeof(*before));
    swf511_reference references[2]={{0}};
    swf511_registry registry={references,2u};
    swf511_pair_route result={NULL,NULL,0u,0u};
    swf511_independent_proof all_true_synthetic={1u,1u,1u,1u,1u,1u};
    swf511_pair_request req={"ax","ArmRestrain",0u,1u,0u,1u,1u,0u,NULL};
    assert(actual && before);
    references[0].lane=0u;references[1].lane=1u;
    (void)strcpy(references[0].actor,"ax");
    (void)strcpy(references[1].actor,"ax");
    (void)strcpy(references[0].stem,"ArmRestrain");
    (void)strcpy(references[1].stem,"ArmRestrain");
    actual->obj[0].active=1;actual->obj[1].active=1;
    actual->obj[0].wrestler=0;actual->obj[1].wrestler=1;
    (void)memcpy(before,actual,sizeof(*actual));
    assert(swf511_prepare_pair(&registry,&req,&result)==SWF511_UNVERIFIED);
    assert(!memcmp(actual,before,sizeof(*actual)));
    req.proof=&all_true_synthetic; /* Contract test; not genuine donor authentication. */
    assert(swf511_prepare_pair(&registry,&req,&result)==SWF511_OK);
    assert(!memcmp(actual,before,sizeof(*actual)));
    req.royal_rumble_scene=1u;
    assert(swf511_prepare_pair(&registry,&req,&result)==SWF511_PROTECTED_SCENE);
    assert(!memcmp(actual,before,sizeof(*actual)));
    free(actual);free(before);
    return 0;
}
