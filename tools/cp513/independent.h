#ifndef CP513_INDEPENDENT_H
#define CP513_INDEPENDENT_H
#include "engine.h"
/* Tile numbers refer to previously injected, owned 16x16 tiles. */
typedef struct { int16_t dx, dy; unsigned tile; } swf_cell;
typedef struct {
    const uint16_t *pens;
    const swf_cell *cells;
    unsigned count;
} swf_pose;
typedef int (*swf_resolver)(int id, unsigned pose, swf_pose *out);
void swf_set_resolver(swf_resolver resolve);
#endif
