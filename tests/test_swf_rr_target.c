#include "swf_rr_target.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    assert(swf_rr_target_score(120,10,470,466,796,20,100,0) == 70);
    assert(swf_rr_target_score(120,10,470,466,796,20,100,1) <
           swf_rr_target_score(30,10,620,466,796,100,100,1));
    assert(swf_rr_target_score(120,10,470,466,796,100,100,1) == 70);
    assert(swf_rr_target_score(120,10,620,466,796,20,100,1) == 54);
    assert(swf_rr_target_score(120,10,470,466,796,20,100,1) == -70);
    assert(swf_rr_target_score(120,10,470,796,466,20,100,1) == 70);
    puts("CP349 Rumble target pressure: PASS");
    return 0;
}
