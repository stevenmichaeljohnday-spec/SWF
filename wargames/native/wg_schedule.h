#ifndef SWF_WG_SCHEDULE_H
#define SWF_WG_SCHEDULE_H
/* Demonstration event order scaffolding: each team begins with one man;
   the side holding the advantage supplies arrivals 3,5,7,9. */
int wg_team_slot(int team,int team_position);
int wg_arrival_slot(int overall_position,int advantage_team);
int wg_entry_position(int slot);
#endif
