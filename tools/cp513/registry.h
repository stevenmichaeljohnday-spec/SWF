#ifndef SWF_REGISTRY_H
#define SWF_REGISTRY_H
#include "independent.h"
#include <stddef.h>

/* Permanent identity/configuration pairs are independent of runtime slots.
   All pointed-to assets must remain immutable and alive while registered. */
typedef struct {
    uint64_t person;
    uint32_t configuration, gimmick;
    unsigned height_mm, weight_g, reach, radius, hp, power, speed;
    unsigned ai_attack, ai_defend;
    const swf_pose *poses;
    unsigned pose_count;
    const uint16_t *durations, *moves;
    unsigned move_count;
    uint32_t portrait, selection, entrance, victory;
} swf_record;

typedef struct {
    swf_record records[1024];
    size_t count;
} swf_registry;

const char *swf_register(swf_registry *, const swf_record *, int *handle);
const swf_record *swf_find(const swf_registry *, int handle);
int swf_admit(const swf_registry *, int handle, eng_obj *, int x, int y, int side);
#endif
