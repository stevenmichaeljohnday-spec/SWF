#ifndef SWF_WF_NATIVE_PAIR_ENGINE_ADAPTER_H
#define SWF_WF_NATIVE_PAIR_ENGINE_ADAPTER_H
#include "engine.h"
#include <stdint.h>
/* Optional, read-only hook for an isolated native scratch build.
 * No engine-state writes, no damage override, no automatic finish. */
void wf_native_pair_engine_tick(const eng_state *st, int rumble_armed);
void wf_native_pair_engine_reset(void);
uint64_t wf_native_pair_engine_starts(void);
uint64_t wf_native_pair_engine_ends(void);
#endif
