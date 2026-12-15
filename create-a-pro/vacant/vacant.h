#ifndef SWF_CAP0_VACANT_H
#define SWF_CAP0_VACANT_H
#include "../cap0/cap0.h"
#include <stdbool.h>
#include <stdint.h>
#define CAP0_VACANT_NAME "VACANT"
#define CAP0_VACANT_STOCK 12u
#define CAP0_VACANT_SLOTS 64u
#define CAP0_VACANT_UNMAPPED 0xFFu
/* Owns moves and donor audit provenance by value; no live donor pointer. */
typedef struct {
 cap0_wrestler wrestler;
 uint8_t donor_by_input[CAP0_VACANT_SLOTS];
} cap0_vacant_recipe;
typedef struct {
 unsigned assigned_inputs, unmapped_unique_moves, unique_moves, distinct_donors;
 uint32_t donor_mask;
} cap0_vacant_audit;
typedef enum {
 CAP0_VACANT_OK=0, CAP0_VACANT_NULL, CAP0_VACANT_RANGE,
 CAP0_VACANT_INVALID, CAP0_VACANT_CORRUPT
} cap0_vacant_status;
cap0_vacant_status cap0_vacant_create(cap0_vacant_recipe *,uint32_t);
cap0_vacant_status cap0_vacant_clone(cap0_vacant_recipe *,const cap0_vacant_recipe *,uint32_t,const char *);
cap0_vacant_status cap0_vacant_pick(cap0_vacant_recipe *,unsigned input_slot,unsigned stock_donor);
cap0_vacant_status cap0_vacant_tune(cap0_vacant_recipe *,unsigned aggression,unsigned grappling,cap0_style);
cap0_vacant_status cap0_vacant_audit_moves(const cap0_vacant_recipe *,const uint8_t coverage[256],cap0_vacant_audit *);
uint32_t cap0_vacant_stock_crc32(void);
#endif
