#ifndef SWF_RR_CAPACITY_H
#define SWF_RR_CAPACITY_H
/* Finite Super WrestleFest events allow up to 30 physical wrestlers.
 * Original modes keep their configured cap. No participant is removed
 * or delayed on account of energy; admission is about free object slots. */
unsigned swf_rr_live_capacity(int finite_event, unsigned object_slots,
                              unsigned configured_live_cap);
#endif
