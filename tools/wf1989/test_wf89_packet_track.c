#include "wf89_packet_track.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

static void packet(uint16_t *p, int x, int y, unsigned tile, unsigned bank) {
    unsigned xx = (256u - (unsigned)(x + 16)) & 511u;
    unsigned yy = (256u - (unsigned)(y + 16)) & 511u;
    p[0] = (uint16_t)(yy & 255u);
    p[1] = (uint16_t)(1u | (bank << 4) | ((yy >> 6) & 4u) |
                       ((xx >> 5) & 8u));
    p[2] = (uint16_t)((tile >> 8) & 63u);
    p[3] = (uint16_t)(tile & 255u);
    p[4] = (uint16_t)(xx & 255u);
}
static void two_distinct(void) {
    wf89_tracker t; wf89_tracker_init(&t);
    uint16_t ram[WF89_RAM_WORDS] = {0};
    wf89_packet_observation out[WF89_TRACK_CAP]; size_t n;
    packet(ram, 30, 60, 42, 3); packet(ram + 5, 180, 60, 55, 4);
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, 2, &n) == 0);
    assert(n == 2 && out[0].track_id == 1 && out[1].track_id == 2);
    packet(ram, 34, 62, 42, 3); packet(ram + 5, 176, 62, 55, 4);
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, 2, &n) == 0);
    assert(out[0].track_id == 1 && out[1].track_id == 2);
    assert(out[0].age == 2 && !out[0].ambiguous && !out[0].owner_verified);
    packet(ram, 180, 60, 42, 3);
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, 2, &n) == 0);
    assert(out[0].track_id == 3 && out[0].age == 1);
    wf89_tracker before = t;
    wf89_packet_observation saved[WF89_TRACK_CAP];
    memcpy(saved, out, sizeof(saved));
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, 1, &n) == -1);
    assert(n == 0 && memcmp(&before, &t, sizeof(t)) == 0);
    assert(memcmp(saved, out, sizeof(saved)) == 0);
}
static void crossing_duplicates(void) {
    wf89_tracker t; wf89_tracker_init(&t);
    uint16_t ram[WF89_RAM_WORDS] = {0};
    wf89_packet_observation out[WF89_TRACK_CAP]; size_t n;
    packet(ram, 50, 70, 42, 3); packet(ram + 5, 58, 70, 42, 3);
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, 2, &n) == 0);
    assert(out[0].track_id == 1 && out[1].track_id == 2);
    packet(ram, 52, 70, 42, 3); packet(ram + 5, 56, 70, 42, 3);
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, 2, &n) == 0);
    assert(out[0].track_id == 3 && out[1].track_id == 4);
    assert(out[0].ambiguous && out[1].ambiguous);
    assert(out[0].candidate_count == 2 && out[1].candidate_count == 2);
    assert(out[0].age == 1 && !out[0].owner_verified);
}
static void packet_reordering(void) {
    wf89_tracker t; wf89_tracker_init(&t);
    uint16_t ram[WF89_RAM_WORDS] = {0};
    wf89_packet_observation out[WF89_TRACK_CAP]; size_t n;
    packet(ram, 10, 40, 77, 2); packet(ram + 5, 180, 40, 77, 2);
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, 2, &n) == 0);
    packet(ram, 180, 40, 77, 2); packet(ram + 5, 10, 40, 77, 2);
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, 2, &n) == 0);
    assert(out[0].track_id == 2 && out[1].track_id == 1);
    assert(out[0].age == 2 && out[1].age == 2);
}
static void empty_and_capacity(void) {
    wf89_tracker t; wf89_tracker_init(&t);
    uint16_t ram[WF89_RAM_WORDS] = {0};
    wf89_packet_observation out[WF89_TRACK_CAP]; size_t n = 99;
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, 0, &n) == 0);
    assert(n == 0 && t.frame_index == 1);
    for (size_t i = 0; i < WF89_TRACK_CAP; ++i)
        packet(ram + i * 5u, (int)(i % 30u) * 4,
               (int)(i / 30u) * 8, (unsigned)i + 1u, 0);
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, WF89_TRACK_CAP, &n) == 0);
    assert(n == WF89_TRACK_CAP && t.count == WF89_TRACK_CAP);
    wf89_tracker before = t;
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, WF89_TRACK_CAP - 1u, &n) == -1);
    assert(n == 0 && memcmp(&before, &t, sizeof(t)) == 0);
    t.next_id = UINT32_MAX;
    /* Existing uniquely matched packets do not consume another identifier. */
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, WF89_TRACK_CAP, &n) == 0);
    assert(n == WF89_TRACK_CAP && out[0].age == 2);
    ram[1] = 0;
    before = t;
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, WF89_TRACK_CAP, &n) == 0);
    assert(n == WF89_TRACK_CAP - 1u);
    assert(t.next_id == UINT32_MAX);
    packet(ram, 10, 10, 700, 3);
    before = t;
    assert(wf89_tracker_frame(&t, ram, WF89_RAM_WORDS, out, WF89_TRACK_CAP, &n) == -1);
    assert(n == 0 && memcmp(&before, &t, sizeof(t)) == 0);
}
int main(void) {
    two_distinct(); crossing_duplicates(); packet_reordering(); empty_and_capacity();
    puts("CP428_PACKET_AMBIGUITY_PASS"); return 0;
}
