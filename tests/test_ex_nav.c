#include "ex_nav.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void tap(ex_nav *s,unsigned v){ex_nav_step(s,v);ex_nav_step(s,0);}
int main(void){
    ex_nav s={0};ex_nav_begin(&s);
    assert(s.type==EX_TAG&&s.page==0&&s.match_active==0);
    assert(ex_nav_capacity(EX_WARGAMES)==4);
    assert(ex_nav_visible_variants(EX_WARGAMES)==2);
    assert(ex_nav_capacity(EX_RUMBLE)==1&&ex_nav_visible_variants(EX_RUMBLE)==1);
    assert(ex_nav_visible_variants(EX_TAG)==0);
    assert(ex_nav_step(&s,0x10)==EX_LAUNCH_MATCH);
    ex_nav_return(&s);assert(s.page==0&&s.return_pending&&!s.match_active);
    ex_nav_begin(&s);assert(s.type==EX_TAG&&s.page==0);
    ex_nav_step(&s,0);tap(&s,1);assert(s.type==EX_RUMBLE);
    tap(&s,0x10);assert(s.page==1&&s.variant==0);
    tap(&s,1);assert(s.variant==0);
    assert(ex_nav_step(&s,0x10)==EX_LAUNCH_MATCH&&s.match_active);
    ex_nav_return(&s);ex_nav_begin(&s);
    assert(s.page==1&&s.type==EX_RUMBLE&&s.variant==0);
    tap(&s,0x20);assert(s.page==0);tap(&s,1);assert(s.type==EX_WARGAMES);
    tap(&s,0x10);assert(s.page==1&&s.variant==0);
    tap(&s,1);assert(s.variant==1);
    tap(&s,1);assert(s.variant==0);
    tap(&s,2);assert(s.variant==1);
    assert(ex_nav_step(&s,0x10)==EX_LAUNCH_MATCH);
    ex_nav_return(&s);ex_nav_begin(&s);
    assert(s.page==1&&s.type==EX_WARGAMES&&s.variant==1);
    s.variant=EX_WHATIF_88;assert(ex_nav_step(&s,0x10)==EX_NO_ACTION);
    assert(!s.match_active);ex_nav_step(&s,0);
    assert(ex_nav_step(&s,0x20)==EX_NO_ACTION&&s.page==0);
    ex_nav_step(&s,0);
    assert(ex_nav_step(&s,0x20)==EX_BACK_MODE);
    ex_nav_step(&s,0);
    puts("CP360 Exhibition: tag/rumble/WarGames routes, 4-slot capacity, hidden variants and return context PASS");
}
