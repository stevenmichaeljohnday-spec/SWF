#include "swf_rr_throw_source.h"
int swf_rr_throw_source_valid(unsigned move_id, int attacker_slot, int victim_slot,
                              int attacker_partner, int victim_partner,
                              int attacker_active, int victim_active)
{
    /* Three existing grapple-release paths: press slam / forward slam / backdrop.
       Does not treat mere rope proximity as a valid source. */
    if (move_id != 0x19u && move_id != 0x24u && move_id != 0x30u) return 0;
    if (!attacker_active || !victim_active || attacker_slot < 0 || victim_slot < 0 ||
        attacker_slot == victim_slot) return 0;
    return attacker_partner == victim_slot && victim_partner == attacker_slot;
}
