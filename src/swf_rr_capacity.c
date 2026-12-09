#include "swf_rr_capacity.h"
unsigned swf_rr_live_capacity(int finite_event, unsigned object_slots,
                              unsigned configured_live_cap)
{
    unsigned wanted = finite_event ? 30u : configured_live_cap;
    if (wanted < 2) wanted = 2;
    return wanted > object_slots ? object_slots : wanted;
}
