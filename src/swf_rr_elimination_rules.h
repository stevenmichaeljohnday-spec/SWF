#ifndef SWF_RR_ELIMINATION_RULES_H
#define SWF_RR_ELIMINATION_RULES_H
/* Pure competition rules shared by the native engine and CI tests.
 * The rule is specific to the finite SWF Rumble event and intentionally
 * leaves legacy Golden Master and unrelated match types untouched. */
typedef enum {
    SWF_RR_ELIM_OVER_TOP_ROPE = 1,
    SWF_RR_ELIM_PINFALL = 2,
    SWF_RR_ELIM_SUBMISSION = 3,
    SWF_RR_ELIM_ENERGY_KO = 4
} swf_rr_elimination_cause;
int swf_rr_ropes_only(unsigned native_event_enabled, unsigned rumble_active);
int swf_rr_elimination_permitted(unsigned native_event_enabled,
                                 unsigned rumble_active,
                                 swf_rr_elimination_cause cause);
#endif
