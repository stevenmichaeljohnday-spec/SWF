#include "actor_moves.h"
#include <string.h>
int actor_candidate(const actor_moves *a,size_t na,const wf_move *m,size_t nm,unsigned slot,int status,unsigned ordinal,wf_move_candidate *out){
 if(!out)return WF_MOVE_BAD_INPUT;
 memset(out,0,sizeof *out);
 if(!a||!m)return WF_MOVE_BAD_INPUT;
 const actor_moves *found=0;
 for(size_t i=0;i<na;i++)if(a[i].slot==slot){if(found)return WF_MOVE_INVALID;found=&a[i];}
 if(!found)return WF_MOVE_MISSING;
 return wf_move_candidate_at(m,nm,found->groups,found->count,status,ordinal,out);
}
