#ifndef SWF_LINEUP_H
#define SWF_LINEUP_H
#include "registry.h"

/* Callers choose eligibility and ordering. Only stable keys cross mode boundaries. */
typedef struct {
    uint32_t person, configuration;
    int port; /* -1 for CPU */
    int x, y;
} swf_pick;
typedef enum { SWF_TEAMS, SWF_FREE_FOR_ALL } swf_format;
typedef struct {
    swf_format format;
    unsigned count, first_team;
    swf_pick picks[ENG_MAX_OBJS]; /* first team followed by second, or bell order */
} swf_lineup;

/* Staged objects only. Never hand to the legacy live update. */
typedef struct {
    eng_obj objects[ENG_MAX_OBJS];
    swf_format format;
} swf_staging;
const char *swf_stage(const swf_registry *, const swf_lineup *, swf_staging *);
#endif
