#ifndef SWF_WF89_PACKET_TRACK_H
#define SWF_WF89_PACKET_TRACK_H
#include "wf89_video.h"
#include <stddef.h>
#include <stdint.h>
#define WF89_TRACK_CAP WF89_MAX_SPRITES
typedef struct {
    uint32_t track_id;
    uint16_t packet_index, tile;
    uint8_t bank, chain, flipx, flipy;
    int16_t x,y;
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
    int16_t x,y;
    uint8_t owner_verified;
} wf89_packet_observation;
void wf89_tracker_init(wf89_tracker *tracker);
/* Tracking is provisional sprite-packet continuity, NOT wrestler ownership. */
int wf89_tracker_frame(wf89_tracker *tracker, const uint16_t *ram,
                       size_t ram_words, wf89_packet_observation *out,
                       size_t capacity, size_t *out_count);
#endif
