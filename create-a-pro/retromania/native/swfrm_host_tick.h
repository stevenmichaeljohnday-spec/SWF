#ifndef SWFRM_HOST_TICK_H
#define SWFRM_HOST_TICK_H
#include "engine.h"
#include <stdint.h>
/* A production eng_update observation boundary. No authority to mutate
 * native engine state: callbacks read copies, and mutations are reverted.
 * Optional sidecar can attach only after its independent evidence gates. */
typedef int (*swfrm_host_observer)(const eng_state *before,
                                  const eng_state *after, void *context);
typedef struct {
    swfrm_host_observer observer;
    void *context;
    uint64_t engine_ticks, accepted, refused, rollback_repairs;
    uint8_t enabled;
} swfrm_host_hook;
enum {SWFRM_HOST_OK=0, SWFRM_HOST_SKIPPED=1,
      SWFRM_HOST_REFUSED=-1, SWFRM_HOST_INVALID=-2,
      SWFRM_HOST_MUTATION_REPAIRED=-3};
int swfrm_host_attach(swfrm_host_hook *hook,swfrm_host_observer callback,
                      void *context,int explicit_opt_in);
/* This is an OPT-IN wrapper around actual eng_update, not a substitute for it.
 * If callback reports refusal or mutates the live state, the native update
 * remains committed while the observer effect is rejected; the pristine native
 * after-state is restored if unexpectedly altered. A rejected observer never
 * rewinds Golden Master engine frames. */
int swfrm_host_tick(eng_state *st,void (*native_update)(eng_state *),
                    swfrm_host_hook *hook);
#endif
