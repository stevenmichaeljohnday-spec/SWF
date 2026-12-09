#ifndef WG_TEAM_POLICY_H
#define WG_TEAM_POLICY_H
#include <stdint.h>
#define WG_TEAM_SLOTS 12
/* Pure-C combat eligibility; does not require the proprietary engine. */
typedef struct {
    int32_t x, y; /* 16.16 world coordinates */
    uint8_t active, team, ring, queued, eliminated, transferring, apron;
} wg_combatant;
int wg_can_fight(const wg_combatant *a, const wg_combatant *b);
int wg_choose_opponent(const wg_combatant *all, int count, int self);
#endif
