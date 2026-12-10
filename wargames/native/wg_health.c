#include "wg_health.h"
unsigned wg_entry_percent(unsigned position){return position<5 ? 200u-25u*position : 100u;}
uint16_t wg_entry_max(uint16_t base, unsigned position){
    unsigned long v=((unsigned long)base*wg_entry_percent(position)+50u)/100u;
    return (uint16_t)(v>32767u?32767u:v);
}
unsigned wg_energy_fill(uint16_t hp,uint16_t max,unsigned cells){
    if(!max||!cells)return 0;
    if(hp>=max)return cells;
    return (unsigned)(((unsigned long)hp*cells)/max);
}
