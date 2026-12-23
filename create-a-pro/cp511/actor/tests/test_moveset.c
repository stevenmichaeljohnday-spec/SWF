#include "swf_factory_moveset.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
int main(void){
    const swfm_profile *s=swfm_get_profile(SWFM_SAVAGE_2012);
    const swfm_profile *b=swfm_get_profile(SWFM_BULLDOG_1992);
    assert(s&&b&&s!=b);
    assert(swfm_valid(s)&&swfm_valid(b));
    assert(s->finisher_slot==SWFM_AERIAL_TOP);
    assert(b->finisher_slot==SWFM_GRAPPLE_FOURTH);
    assert(!strcmp(swfm_finisher(s),"Diving Elbow Drop"));
    assert(!strcmp(swfm_finisher(b),"Running Powerslam"));
    assert(!strcmp(swfm_move(b,SWFM_GRAPPLE_STANDARD),"Piledriver"));
    assert(!strcmp(swfm_move(b,SWFM_GRAPPLE_SECONDARY),"Gorilla Press Slam"));
    assert(!strcmp(swfm_move(b,SWFM_GRAPPLE_POWER),"Delayed Vertical Suplex"));
    assert(!strcmp(swfm_move(b,SWFM_STRIKE_SECONDARY),"Headbutt"));
    assert(swfm_move(b,SWFM_WHIP_REBOUND)==0);
    assert(swfm_move(s,SWFM_CORNER_ATTACK)==0);
    assert(swfm_get_profile((swfm_wrestler)-1)==0);
    assert(swfm_get_profile((swfm_wrestler)3)==0);
    assert(swfm_move(b,(swfm_slot)99)==0);
    puts("PASS approved dual moveset profiles, four grapples, aerial/grapple finisher references, unset slots fail closed");
    return 0;
}
