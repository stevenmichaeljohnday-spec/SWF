#ifndef SWF_WF2012_NATIVE_BRIDGE_H
#define SWF_WF2012_NATIVE_BRIDGE_H
#include <stddef.h>
#include <stdint.h>
/* Only a verified, explicit crosswalk may translate a donor move to a native
 * WrestleFest 8-bit move code. 2012 StatusID != 1991 native category.
 * 0xFF is a stock sentinel (run). Never claim a 2012 move means 0xFF.
 */
typedef struct {
    uint8_t native_slot;      /* independent actor id, 12..75 */
    uint8_t native_offset;    /* 0..62 = category * 3 + button column */
    uint8_t donor_status;     /* WrestleFest 2012 source status 0..8 */
    uint8_t donor_ordinal;    /* source group candidate 0..3 */
    int16_t expected_donor_id;/* independent source ID validation */
    uint8_t native_move;      /* explicitly verified 1991 engine move code */
} wf2012_crosswalk;
/* Load a validated source-independent route list. Does not change game data. */
int wf2012_bind_routes(const wf2012_crosswalk *routes, size_t count);
/* Call exclusively AFTER package-specific and clone/ROM lookup fallback. */
unsigned wf2012_native_select(unsigned slot, unsigned off, unsigned fallback);
/* Source-linked implementation is compiled only inside private native build. */
#endif
