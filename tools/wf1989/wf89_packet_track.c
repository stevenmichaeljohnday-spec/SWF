#include "wf89_packet_track.h"
#include <limits.h>
#include <string.h>

enum { WF89_MAX_DISPLACEMENT = 32 };

void wf89_tracker_init(wf89_tracker *t) {
    if (t) { memset(t, 0, sizeof(*t)); t->next_id = 1; }
}

static int compatible(const wf89_packet_track *previous, const wf89_sprite *now) {
    if (previous->tile != now->tile || previous->bank != now->bank ||
        previous->chain != now->chain) return 0;
    int dx = (int)previous->x - now->x;
    int dy = (int)previous->y - now->y;
    unsigned distance = (unsigned)(dx < 0 ? -dx : dx) +
                        (unsigned)(dy < 0 ? -dy : dy);
    return distance <= WF89_MAX_DISPLACEMENT;
}

int wf89_tracker_frame(wf89_tracker *t, const uint16_t *ram, size_t words,
                       wf89_packet_observation *out, size_t cap,
                       size_t *out_count) {
    if (out_count) *out_count = 0;
    if (!t || !ram || words != WF89_RAM_WORDS || !out || !out_count ||
        t->count > WF89_TRACK_CAP || t->next_id == 0 ||
        t->frame_index == UINT32_MAX) return -1;

    /* First decode and validate everything without touching caller state. */
    wf89_sprite incoming[WF89_TRACK_CAP];
    uint16_t packet_indices[WF89_TRACK_CAP];
    size_t n = 0;
    for (size_t p = 0; p + 5 <= words; p += 5) {
        wf89_sprite s;
        if (wf89_sprite_decode(ram + p, 0, &s) != WF89_VIDEO_OK) return -1;
        if (!s.enabled) continue;
        if (n >= WF89_TRACK_CAP || s.x < INT16_MIN || s.x > INT16_MAX ||
            s.y < INT16_MIN || s.y > INT16_MAX) return -1;
        incoming[n] = s;
        packet_indices[n] = (uint16_t)(p / 5);
        ++n;
    }
    if (n > cap) return -1;

    /* Bipartite candidate counts deliberately reject competing assignments.
       Two identical tiles crossing or overlapping are not reliable ownership. */
    uint16_t new_candidates[WF89_TRACK_CAP] = {0};
    uint16_t old_candidates[WF89_TRACK_CAP] = {0};
    size_t sole_previous[WF89_TRACK_CAP] = {0};
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < t->count; ++j) {
            if (compatible(&t->active[j], &incoming[i])) {
                ++new_candidates[i];
                ++old_candidates[j];
                sole_previous[i] = j;
            }
        }
    }

    wf89_packet_observation staged[WF89_TRACK_CAP];
    wf89_tracker updated = *t;
    memset(updated.active, 0, sizeof(updated.active));
    updated.count = n;
    for (size_t i = 0; i < n; ++i) {
        const wf89_sprite *s = &incoming[i];
        const int unique = new_candidates[i] == 1 &&
                           old_candidates[sole_previous[i]] == 1;
        const size_t old = unique ? sole_previous[i] : 0;
        const uint8_t ambiguous = (uint8_t)(new_candidates[i] > 1 ||
            (new_candidates[i] == 1 && old_candidates[sole_previous[i]] > 1));
        uint32_t id;
        uint16_t age;
        if (unique) {
            id = t->active[old].track_id;
            if (!id) return -1;
            age = t->active[old].age == UINT16_MAX ? UINT16_MAX :
                  (uint16_t)(t->active[old].age + 1u);
        } else {
            if (updated.next_id == UINT32_MAX) return -1;
            id = updated.next_id++;
            age = 1;
        }
        updated.active[i] = (wf89_packet_track){
            .track_id = id, .packet_index = packet_indices[i],
            .tile = s->tile, .bank = s->bank, .chain = s->chain,
            .flipx = s->flipx, .flipy = s->flipy,
            .x = (int16_t)s->x, .y = (int16_t)s->y,
            .age = age, .matched = (uint8_t)unique,
            .owner_verified = 0
        };
        staged[i] = (wf89_packet_observation){
            .track_id = id, .packet_index = packet_indices[i],
            .tile = s->tile, .bank = s->bank, .chain = s->chain,
            .x = (int16_t)s->x, .y = (int16_t)s->y,
            .owner_verified = 0, .ambiguous = ambiguous,
            .candidate_count = new_candidates[i], .age = age
        };
    }
    updated.frame_index++;
    memcpy(out, staged, n * sizeof(staged[0]));
    *t = updated;
    *out_count = n;
    return 0;
}
