#include "swf_rr_elimination_rules.h"
int swf_rr_ropes_only(unsigned native_event_enabled, unsigned rumble_active)
{ return native_event_enabled != 0 && rumble_active != 0; }
int swf_rr_elimination_permitted(unsigned native_event_enabled,
                                 unsigned rumble_active,
                                 swf_rr_elimination_cause cause)
{
    if (!swf_rr_ropes_only(native_event_enabled, rumble_active)) return 1;
    return cause == SWF_RR_ELIM_OVER_TOP_ROPE;
}
