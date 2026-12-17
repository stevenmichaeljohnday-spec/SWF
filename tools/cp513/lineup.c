#include "lineup.h"

static int find_handle(const swf_registry *r, const swf_pick *pick)
{
    for (size_t i=0; i<r->count; ++i)
        if (pick->person == r->records[i].person &&
            pick->configuration == r->records[i].configuration)
            return ENG_WS_EXT_MAX + (int)i;
    return -1;
}

const char *swf_stage(const swf_registry *r, const swf_lineup *l, swf_staging *out)
{
    static const unsigned slots[2][3]={{0,1,4},{2,3,5}};
    if (!r || !l || !out || l->count<2 || l->count>ENG_MAX_OBJS)
        return "invalid lineup";
    int teams=l->format==SWF_TEAMS;
    if (teams) {
        if (!l->first_team || l->first_team>3 || l->first_team>=l->count ||
            l->count-l->first_team>3) return "invalid team sizes";
    } else if (l->format!=SWF_FREE_FOR_ALL || l->first_team)
        return "invalid format";

    swf_staging next={.format=l->format};
    unsigned ports=0;
    for (unsigned i=0;i<l->count;i++) {
        const swf_pick *p=&l->picks[i];
        int id=find_handle(r,p);
        if (id<0) return "unknown identity or configuration";
        if (p->port < -1 || p->port>3) return "invalid controller";
        if (p->port>=0) {
            unsigned bit=1u<<p->port;
            if (ports&bit) return "duplicate controller";
            ports|=bit;
        }
        unsigned side=teams && i>=l->first_team;
        unsigned k=side ? i-l->first_team : i;
        unsigned n=side ? l->count-l->first_team : l->first_team;
        eng_obj *o=&next.objects[teams ? slots[side][k] : i];
        if (!swf_admit(r,id,o,p->x,p->y,side)) return "invalid spawn";
        o->rescue=-1;
        if (teams && n>1) o->teammate=slots[side][(k+1)%n];
        if (!teams || !k) o->role|=RF_LEGAL;
        if (!teams) o->facing=(i&1) ? 0 : 0x8000;
        o->input=p->port;
        if (p->port>=0) o->role|=RF_PAD;
        else if (teams && k) {
            o->driver|=DRV_AUTOPILOT;
            o->tag_flags|=TF_RECALL;
        } else {
            o->cpu=1;
            o->ai_b6|=0x80;
        }
    }
    *out=next;
    return NULL;
}
