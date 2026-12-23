#include "swf_factory_moveset.h"
#include <stddef.h>
/* Approved specification 15 December 2026. NULL means NOT YET DECIDED,
 * not a generic auto-fill, and must never be silently dispatched. */
static const swfm_profile profiles[SWFM_WRESTLER_COUNT]={
    {SWFM_SAVAGE_2012,"Randy Savage (2012 donor)",{
        "Vertical Suplex","Snapmare","Atomic Drop","Piledriver",
        "Punch","Kick","Swinging Clothesline","High Knee","Back Body Drop",
        "Force Stomp","Elbow Drop","Boston Crab",NULL,
        "Diving Elbow Drop","Tag Elbow Drop"
    },SWFM_AERIAL_TOP},
    {SWFM_BULLDOG_1992,"British Bulldog (SummerSlam 1992)",{
        "Piledriver","Gorilla Press Slam","Delayed Vertical Suplex",
        "Running Powerslam","Punch","Headbutt","Clothesline",
        "Shoulder Block",NULL,"Stomp",NULL,"Chinlock",
        "Shoulder Thrusts","Diving Headbutt",NULL
    },SWFM_GRAPPLE_FOURTH}
};
const swfm_profile *swfm_get_profile(swfm_wrestler who){
    return (int)who>=0 && (int)who<SWFM_WRESTLER_COUNT?&profiles[who]:0;
}
const char *swfm_move(const swfm_profile *p,swfm_slot slot){
    return p && (int)slot>=0 && slot<SWFM_SLOT_COUNT?p->moves[slot]:0;
}
const char *swfm_finisher(const swfm_profile *p){
    return p?swfm_move(p,p->finisher_slot):0;
}
int swfm_valid(const swfm_profile *p){
    if(!p || !p->display_name || !swfm_finisher(p))return 0;
    for(int i=SWFM_GRAPPLE_STANDARD;i<=SWFM_GRAPPLE_FOURTH;++i)
        if(!p->moves[i])return 0;
    return 1;
}
