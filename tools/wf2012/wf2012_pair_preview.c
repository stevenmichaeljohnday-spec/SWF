#include "wf2012_pair_preview.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define ATTACK_N 14
#define VICTIM_N 12
static const unsigned attacker_backbreaker[ATTACK_N]={640,640,641,641,642,642,643,643,644,644,645,645,646,646};
static const unsigned victim_backbreaker[VICTIM_N]={647,647,648,648,649,649,650,650,651,651,652,652};
static const unsigned attacker_ddt[ATTACK_N]={653,653,654,654,655,655,656,656,657,657,658,658,659,659};
static const unsigned victim_ddt[VICTIM_N]={660,660,661,661,662,662,663,663,664,664,665,665};
int wf2012_pair_victim_index(int a) {
    if(a<0 || a>=ATTACK_N)return -1;
    return a*VICTIM_N/ATTACK_N;
}
int wf2012_pair_preview_pose(int wrestler, int64_t frame,
                             unsigned *pose, int *offset_x) {
    const char *m=getenv("WF2012_PAIR_PREVIEW");
    if(!m || !pose || !offset_x)return 0;
    const unsigned *attack=0,*victim=0;
    int raw_offset=0;
    if(!strcmp(m,"backbreaker")){
        attack=attacker_backbreaker;victim=victim_backbreaker;raw_offset=60;
    }else if(!strcmp(m,"ddt")){
        attack=attacker_ddt;victim=victim_ddt;raw_offset=30;
    }else return 0;
    int attacker=45,victim_id=71;
    const char *startstr=getenv("WF2012_PAIR_BEGIN");
    const char *as=getenv("WF2012_PAIR_ATTACKER"),*vs=getenv("WF2012_PAIR_VICTIM");
    if(as)attacker=atoi(as);
    if(vs)victim_id=atoi(vs);
    if(attacker==victim_id || attacker<12 || attacker>=76 || victim_id<12 || victim_id>=76 ||
       (wrestler!=attacker && wrestler!=victim_id))return 0;
    /* A character's original source may intentionally contain none_sprite.
     * A recipient may have victim frames even when they cannot execute the
     * same move as attacker. Guard each ROLE, not the entire paired move. */
    int attack_bit=(!strcmp(m,"backbreaker"))?0:2;
    int victim_bit=attack_bit+1;
    if(!(wf2012_pair_native_role_mask[attacker]&(1u<<attack_bit)) ||
       !(wf2012_pair_native_role_mask[victim_id]&(1u<<victim_bit)))return 0;
    int64_t start=startstr?atoll(startstr):60;
    if(start<0 || frame<start || frame>=start+ATTACK_N)return 0;
    int ord=(int)(frame-start);
    /* Source samples are in 2012 engine's order. Synchronising 14/12 with
       floor mapping is PROVISIONAL: true donor 2012 temporal phases unknown. */
    int is_victim=(wrestler==victim_id);
    *pose=is_victim?victim[wf2012_pair_victim_index(ord)]:attack[ord];
    *offset_x=is_victim?(raw_offset*41+50)/100:0; /* source units, 41%-scaled */
    return 1;
}
