/* Source reference diagnostics only; no actor ownership or gameplay claims. */
#include "wf89_packet_track.h"
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int read_words(const char *root, unsigned long long frame, uint16_t words[WF89_RAM_WORDS]) {
    char path[4096];
    int size = snprintf(path, sizeof(path), "%s/frame_%06llu_sprite.bin", root, frame);
    if (size < 0 || (size_t)size >= sizeof(path)) return -1;
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    uint8_t bytes[WF89_RAM_WORDS * 2u];
    size_t n = fread(bytes, 1, sizeof(bytes), f);
    int excess = fgetc(f);
    int error = ferror(f);
    fclose(f);
    if (n != sizeof(bytes) || excess != EOF || error) return -1;
    for (size_t j=0; j<WF89_RAM_WORDS; ++j)
        words[j] = (uint16_t)(((uint16_t)bytes[2*j]<<8)|(uint16_t)bytes[2*j+1]);
    return 0;
}

static int parse_number(const char *s, unsigned long long *out) {
    if (!s || *s == '-' || !*s) return -1;
    char *end = NULL;
    errno = 0;
    unsigned long long n = strtoull(s, &end, 10);
    if (errno || !end || *end) return -1;
    *out = n; return 0;
}

int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "usage: %s CAPTURE_DIR FIRST_FRAME LAST_FRAME PERIOD\n", argv[0]);
        return 2;
    }
    unsigned long long first, last, period;
    if (parse_number(argv[2], &first) || parse_number(argv[3], &last) ||
        parse_number(argv[4], &period) || period==0 || first>last ||
        first>999999999999ULL || last>999999999999ULL ||
        (last-first)%period || (last-first)/period>=20000ULL) {
        fprintf(stderr,"invalid frame range\n"); return 2;
    }
    wf89_tracker tracker;
    wf89_tracker_init(&tracker);
    /* Python audit must approve matching palette pairs and hashes first. */
    puts("frame,packet,track_id,tile,bank,chain,x,y,age,ambiguous,candidates,owner_verified");
    for (unsigned long long f=first;; f+=period) {
        uint16_t ram[WF89_RAM_WORDS];
        wf89_packet_observation observations[WF89_TRACK_CAP];
        size_t count=0;
        if (read_words(argv[1], f, ram) ||
            wf89_tracker_frame(&tracker, ram, WF89_RAM_WORDS, observations,
                               WF89_TRACK_CAP, &count)) {
            fprintf(stderr,"source RAM unavailable or invalid at frame %llu\n",f);
            return 1;
        }
        for (size_t i=0;i<count;++i) {
            const wf89_packet_observation *o=&observations[i];
            printf("%llu,%u,%u,%u,%u,%u,%d,%d,%u,%u,%u,%u\n",
                   f,o->packet_index,o->track_id,o->tile,o->bank,o->chain,
                   o->x,o->y,o->age,o->ambiguous,o->candidate_count,o->owner_verified);
        }
        if (f==last) break;
    }
    return 0;
}
