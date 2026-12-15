#ifndef SWFRM_HOST_LIVE_ADAPTER_H
#define SWFRM_HOST_LIVE_ADAPTER_H
#include "swfrm_host_tick.h"
#include "swfrm_live_engine_bridge.h"
#include <stddef.h>
#include <stdint.h>
/* Connects an independently approved CP494 shadow to the CP495 live engine
 * update hook. No source move is allowed merely because a hook exists. */
typedef struct {
 swfrm_live_bridge *bridge;
 uint8_t *rgba;
 size_t rgba_bytes;
 swfrm_stage_diagnostics *diagnostics;
 size_t diagnostic_capacity;
 swfrm_live_observation *observation;
 uint64_t attempts, accepted, refused;
} swfrm_host_live_adapter;
int swfrm_host_live_attach(swfrm_host_hook *host,swfrm_host_live_adapter *adapter,
 swfrm_live_bridge *authenticated_bridge,
 uint8_t *rgba,size_t rgba_bytes,
 swfrm_stage_diagnostics *diagnostics,size_t diagnostic_capacity,
 swfrm_live_observation *observation,int explicit_opt_in);
#endif
