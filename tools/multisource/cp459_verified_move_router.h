#ifndef SWF_CP459_VERIFIED_MOVE_ROUTER_H
#define SWF_CP459_VERIFIED_MOVE_ROUTER_H
#include <stdint.h>
#include <stddef.h>
#include "cp448_move_events.h"

/* An independent native route uses verified sprite coverage and original
 * performer/config identity, never a stock-actor fallback. Provenance
 * flags are reviewer assertions, not automatic artwork certification. */
#define SWF459_MAX_ROUTES 256u
#define SWF459_INDEPENDENT_PACKAGE_MIN 44u
typedef struct {
 uint64_t performer_id;
 uint32_t config_id, native_package_id, source_library_id;
 uint8_t source_provenance_reviewed, geometry_reviewed;
 swf_move_event move;
} swf459_route;
typedef struct {
 swf459_route routes[SWF459_MAX_ROUTES];
 size_t count;
} swf459_registry;
typedef struct {
 swf_move_event active_move;
 uint64_t performer_id;
 uint32_t config_id, native_event_id, next_frame;
 uint8_t active, contact_emitted;
} swf459_playback;
enum {SWF459_OK=0,SWF459_INVALID=-1,SWF459_UNVERIFIED=-2,
      SWF459_DUPLICATE=-3,SWF459_UNMAPPED=-4,SWF459_FINISHED=-5};
int swf459_route_add(swf459_registry *registry,const swf459_route *candidate);
int swf459_start(const swf459_registry *registry,uint64_t performer_id,
 uint32_t config_id,uint32_t native_package_id,uint32_t native_event_id,
 swf459_playback *out);
int swf459_tick(swf459_playback *playback,swf_move_sample *out);
#endif
