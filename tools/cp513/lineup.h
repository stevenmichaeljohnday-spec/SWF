#ifndef SWF_LINEUP_H
#define SWF_LINEUP_H
#include "registry.h"

/* Callers choose eligibility and ordering. Only stable keys cross mode boundaries. */
typedef struct {
    uint64_t person;
    uint32_t configuration;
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

/* Entrant indices remain stable across active slot reuse. */
typedef struct {
    swf_pick pick;
    size_t elimination; /* one-based order, zero until elimination */
} swf_entrant;
typedef struct {
    const swf_registry *registry;
    size_t total, next, active, limit;
    size_t occupant[ENG_MAX_OBJS]; /* entry index, SIZE_MAX if empty */
    swf_staging stage;
    swf_entrant entries[];
} swf_field;

/* Caller frees the returned field. Keep registry and assets alive. */
swf_field *swf_field_create(const swf_registry *, const swf_pick *, size_t total,
                            unsigned bell, unsigned limit, const char **error);
const char *swf_enter_next(swf_field *);
const char *swf_eliminate(swf_field *, unsigned slot, size_t expected_entry);
const swf_entrant *swf_survivor(const swf_field *);
#endif
