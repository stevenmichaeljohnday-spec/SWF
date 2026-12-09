#ifndef SWF_RR_THROW_SOURCE_H
#define SWF_RR_THROW_SOURCE_H
/* Native Rumble eligibility is captured before throw_release() unlinks
 * the two wrestlers. Stock mode behavior is not changed by this helper. */
int swf_rr_throw_source_valid(unsigned move_id, int attacker_slot, int victim_slot,
                              int attacker_partner, int victim_partner,
                              int attacker_active, int victim_active);
#endif
