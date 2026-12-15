#include "frame_trace.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>

#define SWF_TRACE_MAX 50000u
static FILE *trace_file;
static uint32_t trace_count;
static int trace_init;

static void init_trace(void) {
    if (trace_init) return;
    trace_init = 1;
    const char *path = getenv("SWF_FRAME_TRACE");
    if (!path || !path[0]) return;
    trace_file = fopen(path, "wb");
    if (!trace_file) return;
    /* Header locks data semantics to sprite emission, not certified contact. */
    if (fputs("{\"schema\":\"swf.native.sprite-emission.v1\",\"certified_contact\":false}\n", trace_file) < 0) {
        fclose(trace_file);
        trace_file = NULL;
        return;
    }
    (void)atexit(swf_frame_trace_close);
}

void swf_frame_trace_observe(const swf_frame_trace_event *e) {
    if (!e) return;
    init_trace();
    if (!trace_file || trace_count >= SWF_TRACE_MAX) return;
    if (e->sprite_first > e->sprite_end || e->sprite_end > 65536u ||
        e->actor_slot < 0 || e->actor_slot >= 64 || e->partner_slot < -1 ||
        e->partner_slot >= 64) return;
    int status = fprintf(trace_file,
        "{\"frame\":%" PRIu32 ",\"actor\":%" PRId32
        ",\"wrestler\":%" PRId32 ",\"partner\":%" PRId32
        ",\"pose\":%" PRIu32 ",\"sx\":%" PRId32
        ",\"sy\":%" PRId32 ",\"sprite_begin\":%" PRIu32
        ",\"sprite_end\":%" PRIu32 ",\"paired_row\":%" PRIu32 "}\n",
        e->frame,e->actor_slot,e->wrestler_id,e->partner_slot,e->pose_word,
        e->sx,e->sy,e->sprite_first,e->sprite_end,e->composed_partner_row);
    if (status < 0) {
        fclose(trace_file);
        trace_file = NULL;
        return;
    }
    trace_count++;
}

void swf_frame_trace_close(void) {
    if (trace_file) {
        fclose(trace_file);
        trace_file = NULL;
    }
}
uint32_t swf_frame_trace_count(void) { return trace_count; }
