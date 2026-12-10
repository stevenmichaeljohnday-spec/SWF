#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "swf_hub_nav.h"
static void key(swf_hub_nav *s,unsigned input){assert(swf_hub_nav_step(s,input)==-1);swf_hub_nav_step(s,0);}
int main(void){
 swf_hub_nav n={0};swf_hub_nav_begin(&n);assert(n.selected==0);
 assert(!strcmp(swf_hub_pillar_name(0),"WRESTLEFEST"));
 assert(!strcmp(swf_hub_pillar_name(3),"TITAN TOWERS"));
 assert(!strcmp(swf_hub_pillar_name(4),"INVALID"));
 key(&n,1);assert(n.selected==1);key(&n,8);assert(n.selected==3);
 key(&n,2);assert(n.selected==2);key(&n,4);assert(n.selected==0);
 key(&n,2);assert(n.selected==1);key(&n,4);assert(n.selected==3);
 key(&n,1);assert(n.selected==2);key(&n,8);assert(n.selected==0);
 assert(swf_hub_nav_step(&n,0x10)==0);
 assert(swf_hub_nav_step(&n,0x10)==-1);
 assert(swf_hub_nav_step(&n,0x30)==-1); /* held select cannot retrigger */
 swf_hub_nav_step(&n,0);assert(swf_hub_nav_step(&n,0x40)==0);
 swf_hub_nav_step(&n,0);key(&n,3);assert(n.selected==0);
 key(&n,12);assert(n.selected==0);
 assert(swf_hub_nav_step(NULL,0x10)==-1);
 puts("CP361 four-pillar navigation, geometry, input edges and invalid combos PASS");
}
