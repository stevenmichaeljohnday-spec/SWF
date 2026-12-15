#ifndef SWF_FACTORY_MOVESET_H
#define SWF_FACTORY_MOVESET_H
/* Symbolic slots, not ROM move IDs and not an engine combat dispatch. */
typedef enum {
    SWFM_GRAPPLE_STANDARD, SWFM_GRAPPLE_SECONDARY, SWFM_GRAPPLE_POWER,
    SWFM_GRAPPLE_FOURTH, SWFM_STRIKE_PRIMARY, SWFM_STRIKE_SECONDARY,
    SWFM_RUNNING_PRIMARY, SWFM_RUNNING_SECONDARY, SWFM_WHIP_REBOUND,
    SWFM_GROUND_PRIMARY, SWFM_GROUND_SECONDARY, SWFM_GROUND_SUBMISSION,
    SWFM_CORNER_ATTACK, SWFM_AERIAL_TOP, SWFM_TAG_DOUBLE,
    SWFM_SLOT_COUNT
} swfm_slot;
typedef enum { SWFM_SAVAGE_2012, SWFM_BULLDOG_1992, SWFM_WRESTLER_COUNT } swfm_wrestler;
typedef struct {
    swfm_wrestler wrestler;
    const char *display_name;
    const char *moves[SWFM_SLOT_COUNT];
    swfm_slot finisher_slot;
    /* A finisher points at a standard gameplay slot; never a fifth grapple. */
} swfm_profile;
const swfm_profile *swfm_get_profile(swfm_wrestler who);
const char *swfm_move(const swfm_profile *p, swfm_slot slot);
const char *swfm_finisher(const swfm_profile *p);
int swfm_valid(const swfm_profile *p);
#endif
