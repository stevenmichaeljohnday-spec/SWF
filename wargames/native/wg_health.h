#ifndef SWF_WG_HEALTH_H
#define SWF_WG_HEALTH_H
#include <stdint.h>
/* Entry position is per-team (0-4); 200/175/150/125/100 percent.
 * Match-only scaling: canonical wrestler base stats are never modified. */
unsigned wg_entry_percent(unsigned team_position);
uint16_t wg_entry_max(uint16_t base_hp, unsigned team_position);
unsigned wg_energy_fill(uint16_t current, uint16_t maximum, unsigned cells);
#endif
