#include "wg_link_guard.h"
#include <assert.h>
#include <stdio.h>
#define FIX(v) ((int32_t)(v)*65536)
int main(void){
 wg_link_body b[4]={{.partner=1,.x=FIX(480),.y=FIX(350),.active=1,.ring=0},
  {.partner=0,.x=FIX(480),.y=FIX(350),.active=1,.held=1,.ring=0},
  {.partner=-1,.active=1,.ring=0},{.partner=-1,.active=1,.ring=1}};
 wg_link_observation h[4]={0};
 for(int t=0;t<300;t++)assert(wg_link_guard_probe(b,4,h,90,96,56)==-1);
 b[1].x=FIX(600);
 for(int t=0;t<89;t++)assert(wg_link_guard_probe(b,4,h,90,96,56)==-1);
 assert(wg_link_guard_probe(b,4,h,90,96,56)==0);
 b[1].x=FIX(500);assert(wg_link_guard_probe(b,4,h,90,96,56)==-1);
 b[1].x=FIX(600);assert(wg_link_guard_probe(b,4,h,90,96,56)==-1);
 b[0].held=0;b[1].held=0;
 for(int t=0;t<150;t++)assert(wg_link_guard_probe(b,4,h,90,96,56)==-1);
 b[1].held=1;b[1].ring=1;
 for(int t=0;t<89;t++)assert(wg_link_guard_probe(b,4,h,90,96,56)==-1);
 assert(wg_link_guard_probe(b,4,h,90,96,56)==0);
 b[1].ring=0;b[1].partner=2;
 for(int t=0;t<150;t++)assert(wg_link_guard_probe(b,4,h,90,96,56)==-1);
 assert(wg_link_guard_probe(NULL,4,h,90,96,56)==-1);
 assert(wg_link_guard_probe(b,0,h,90,96,56)==-1);
 puts("CP362 invalid-pair persistence, legitimate holds, partner validity and guards PASS");
}
