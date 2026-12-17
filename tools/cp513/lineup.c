#include "lineup.h"
#include <stdlib.h>

static int find_handle(const swf_registry *r, const swf_pick *pick)
{
    for (size_t i=0; i<r->count; ++i)
        if (pick->person == r->records[i].person &&
            pick->configuration == r->records[i].configuration)
            return ENG_WS_EXT_MAX + (int)i;
    return -1;
}

static void configure(eng_obj *o, const swf_pick *p, int teams, unsigned k)
{
    o->rescue=-1;
    if (!teams || !k) o->role|=RF_LEGAL;
    if (!teams) o->facing=(k&1) ? 0 : 0x8000;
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

const char *swf_stage(const swf_registry *r, const swf_lineup *l, swf_staging *out)
{
    static const unsigned slots[2][6]={{0,1,4,6,8,10},{2,3,5,7,9,11}};
    if (!r || !l || !out || l->count<2 || l->count>ENG_MAX_OBJS)
        return "invalid lineup";
    int teams=l->format==SWF_TEAMS;
    if (teams) {
        if (!l->first_team || l->first_team>6 || l->first_team>=l->count ||
            l->count-l->first_team>6) return "invalid team sizes";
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
        configure(o,p,teams,k);
        if (teams && n>1) o->teammate=slots[side][(k+1)%n];
    }
    *out=next;
    return NULL;
}

static const char *check_field(const swf_registry *r, const swf_pick *p,
                               size_t total, unsigned bell, unsigned limit)
{
    if (!r || !p || total<2 || total>r->count || bell<2 || bell>total ||
        bell>limit || limit>ENG_MAX_OBJS) return "invalid field";
    unsigned ports=0;
    unsigned char seen[sizeof r->records / sizeof r->records[0]]={0};
    for (size_t i=0;i<total;i++) {
        int id=find_handle(r,p+i);
        if (id<0) return "unknown entrant";
        if (seen[id-ENG_WS_EXT_MAX]++) return "duplicate entrant";
        if ((unsigned)p[i].x>32767 || (unsigned)p[i].y>32767) return "invalid spawn";
        int port=p[i].port;
        if (port < -1 || port>3) return "invalid controller";
        if (port>=0) {
            if (ports & (1u<<port)) return "duplicate controller";
            ports|=1u<<port;
        }
    }
    return NULL;
}

swf_field *swf_field_create(const swf_registry *r, const swf_pick *p, size_t total,
                            unsigned bell, unsigned limit, const char **error)
{
    const char *why=check_field(r,p,total,bell,limit);
    swf_field *f=NULL;
    if (!why) {
        /* total is bounded by the registry's fixed record capacity. */
        f=calloc(1,sizeof *f+total*sizeof *f->entries);
        if (!f) why="allocation failed";
    }
    if (f) {
        f->registry=r;
        f->total=total;
        f->limit=limit;
        f->stage.format=SWF_FREE_FOR_ALL;
        for (unsigned i=0;i<ENG_MAX_OBJS;i++) f->occupant[i]=SIZE_MAX;
        for (size_t i=0;i<total;i++) f->entries[i].pick=p[i];
        for (unsigned i=0;i<bell;i++) {
            why=swf_enter_next(f);
            if (why) { free(f); f=NULL; break; }
        }
    }
    if (error) *error=why;
    return f;
}

const char *swf_enter_next(swf_field *f)
{
    if (!f || f->next>=f->total) return "no pending entrant";
    if (f->active>=f->limit) return "active slots full";
    unsigned slot=0;
    while (slot<f->limit && f->occupant[slot]!=SIZE_MAX) slot++;
    if (slot==f->limit) return "invalid slot map";
    const swf_pick *p=&f->entries[f->next].pick;
    eng_obj o;
    if (!swf_admit(f->registry,find_handle(f->registry,p),&o,p->x,p->y,0))
        return "invalid entrant";
    configure(&o,p,0,slot);
    f->stage.objects[slot]=o;
    f->occupant[slot]=f->next++;
    f->active++;
    return NULL;
}

const char *swf_eliminate(swf_field *f, unsigned slot, size_t expected)
{
    if (!f || slot>=f->limit || expected>=f->next ||
        f->occupant[slot]!=expected) return "stale elimination";
    if (f->active==1 && f->next==f->total) return "field decided";
    f->entries[expected].elimination=f->next-f->active+1;
    f->stage.objects[slot]=(eng_obj){0};
    f->occupant[slot]=SIZE_MAX;
    f->active--;
    return NULL;
}

const swf_entrant *swf_survivor(const swf_field *f)
{
    if (f && f->next==f->total && f->active==1)
        for (unsigned i=0;i<f->limit;i++)
            if (f->occupant[i]!=SIZE_MAX) return &f->entries[f->occupant[i]];
    return NULL;
}
