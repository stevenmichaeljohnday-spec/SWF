#ifndef SWF_WF89_PACKET_TRACK_H
#define SWF_WF89_PACKET_TRACK_H
#include "wf89_video.h"
#include <stddef.h>
#include <stdint.h>
#define WF89_TRACK_CAP WF89_MAX_SPRITES
/* These IDs describe source packet continuity only, never wrestler identity. */
typedef struct {
    uint32_t track_id;
    uint16_t packet_index, tile;
    uint8_t bank, chain, flipx, flipy;
    int16_t x, y;
    uint16_t age;
    uint8_t matched, owner_verified;
} wf89_packet_track;
typedef struct {
    wf89_packet_track active[WF89_TRACK_CAP];
    size_t count;
    uint32_t next_id, frame_index;
} wf89_tracker;
typedef struct {
    uint32_t track_id;
    uint16_t packet_index, tile;
    uint8_t bank, chain;
    int16_t x, y;
    uint8_t owner_verified;
    /* An ambiguity flag forbids interpreting continuity as established. */
    uint8_t ambiguous;
    uint16_t candidate_count, age;
} wf89_packet_observation;
void wf89_tracker_init(wf89_tracker *tracker);
/* Fails atomically for invalid input/capacity/ID overflow.
   Uses unique mutual candidate matches ONLY; any many-to-one or one-to-many
   possible matching causes new provisional IDs and explicit ambiguity flags.
   The output is written only on success; out_count is zeroed on failure. */
int wf89_tracker_frame(wf89_tracker *tracker, const uint16_t *ram,
                       size_t ram_words, wf89_packet_observation *out,
                       size_t capacity, size_t *out_count);
#endif
