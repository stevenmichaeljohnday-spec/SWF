#ifndef SWF_WF_MOVE_LIBRARY_H
#define SWF_WF_MOVE_LIBRARY_H
#include <stddef.h>
#include <stdint.h>
#define WF_MOVE_GROUP_MAX 4u
typedef struct {
    int16_t id,state,type,subtype,energy_damage,motion_damage,rare,attack_position;
} wf_move;
typedef struct {
    int16_t status_id;
    uint8_t count;
    int16_t attack_ids[WF_MOVE_GROUP_MAX];
    int16_t energy_mod[WF_MOVE_GROUP_MAX],motion_mod[WF_MOVE_GROUP_MAX];
    int16_t score_source[WF_MOVE_GROUP_MAX];
} wf_move_group;
typedef struct {
    const wf_move *move;
    int16_t energy_mod,motion_mod,score_source;
} wf_move_candidate;
enum { WF_MOVE_OK=0, WF_MOVE_BAD_INPUT=-1, WF_MOVE_MISSING=-2, WF_MOVE_INVALID=-3 };
int wf_moves_validate(const wf_move *moves,size_t nm,const wf_move_group *groups,size_t ng);
int wf_move_find(const wf_move *moves,size_t nm,int id,const wf_move **found);
int wf_move_candidate_at(const wf_move *moves,size_t nm,const wf_move_group *groups,size_t ng,
                         int status,unsigned ordinal,wf_move_candidate *out);
/* score_source preserves the donor's value, NOT an assumed probability. */
#endif
