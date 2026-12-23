#include "wf_move_library.h"
#include <string.h>
int wf_move_find(const wf_move *m,size_t n,int id,const wf_move **out){
    if(!m||!out)return WF_MOVE_BAD_INPUT;
    *out=0;
    for(size_t i=0;i<n;i++)if(m[i].id==id){*out=&m[i];return WF_MOVE_OK;}
    return WF_MOVE_MISSING;
}
int wf_moves_validate(const wf_move *m,size_t n,const wf_move_group *g,size_t ng){
    if(!m||!n||!g||!ng)return WF_MOVE_BAD_INPUT;
    for(size_t i=0;i<n;i++)for(size_t j=0;j<i;j++)if(m[i].id==m[j].id)return WF_MOVE_INVALID;
    for(size_t i=0;i<ng;i++){
        if(g[i].count==0||g[i].count>WF_MOVE_GROUP_MAX)return WF_MOVE_INVALID;
        for(size_t j=0;j<i;j++)if(g[i].status_id==g[j].status_id)return WF_MOVE_INVALID;
        for(unsigned k=0;k<g[i].count;k++){
            const wf_move *v=0;
            if(wf_move_find(m,n,g[i].attack_ids[k],&v)!=WF_MOVE_OK)return WF_MOVE_INVALID;
        }
    }
    return WF_MOVE_OK;
}
int wf_move_candidate_at(const wf_move *m,size_t n,const wf_move_group *g,size_t ng,
                         int status,unsigned ordinal,wf_move_candidate *out){
    if(!m||!g||!out)return WF_MOVE_BAD_INPUT;
    memset(out,0,sizeof(*out));
    for(size_t i=0;i<ng;i++)if(g[i].status_id==status){
        if(ordinal>=g[i].count||g[i].count>WF_MOVE_GROUP_MAX)return WF_MOVE_INVALID;
        const wf_move *v=0;
        if(wf_move_find(m,n,g[i].attack_ids[ordinal],&v)!=WF_MOVE_OK)return WF_MOVE_MISSING;
        out->move=v;out->energy_mod=g[i].energy_mod[ordinal];
        out->motion_mod=g[i].motion_mod[ordinal];out->score_source=g[i].score_source[ordinal];
        return WF_MOVE_OK;
    }
    return WF_MOVE_MISSING;
}
