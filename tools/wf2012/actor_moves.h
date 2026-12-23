#ifndef ACTOR_MOVES_H
#define ACTOR_MOVES_H
#include "wf_move_library.h"
typedef struct { unsigned slot; const wf_move_group *groups; size_t count; } actor_moves;
int actor_candidate(const actor_moves *actors,size_t na,const wf_move *moves,size_t nm,unsigned slot,int status,unsigned ordinal,wf_move_candidate *out);
#endif
