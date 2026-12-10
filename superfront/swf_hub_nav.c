#include "swf_hub_nav.h"
void swf_hub_nav_begin(swf_hub_nav *nav){if(nav){nav->selected=0;nav->prior=0;}}
const char *swf_hub_pillar_name(int index){
 static const char *const names[]={"WRESTLEFEST","UNIVERSE","EXHIBITION","TITAN TOWERS"};
 return index>=0&&index<SWF_PILLAR_COUNT?names[index]:"INVALID";
}
int swf_hub_nav_step(swf_hub_nav *nav,unsigned pad){
 if(!nav)return -1;
 unsigned rising=pad&~nav->prior;
 nav->prior=pad&0x7fu;
 /* Strict one-axis priority; rejects contradictory directions and avoids
  * moving diagonally two tiles in a single frame. */
 int horizontal=(rising&0x1u)!=0 ? 1 : (rising&0x2u)!=0 ? -1 : 0;
 int vertical=(rising&0x4u)!=0 ? -1 : (rising&0x8u)!=0 ? 1 : 0;
 if((rising&3u)==3u)horizontal=0;
 if((rising&12u)==12u)vertical=0;
 if(horizontal)nav->selected=(nav->selected&2)|((nav->selected&1)^1);
 else if(vertical)nav->selected=(nav->selected&1)|((nav->selected&2)^2);
 if(rising&(0x10u|0x40u))return nav->selected;
 return -1;
}
