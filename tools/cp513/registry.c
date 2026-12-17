#include "wf.h"
#include "registry.h"

const swf_record *swf_find(const swf_registry *r, int id)
{
    if (!r || id < ENG_WS_EXT_MAX || (size_t)(id-ENG_WS_EXT_MAX) >= r->count)
        return NULL;
    return &r->records[id-ENG_WS_EXT_MAX];
}

const char *swf_register(swf_registry *r, const swf_record *d, int *handle)
{
    if (!r || !d || !handle || !d->person || !d->configuration || !d->gimmick)
        return "identity";
    if (!d->height_mm || !d->weight_g || !d->radius || !d->reach) return "geometry";
    if (!d->hp || d->hp > UINT16_MAX || !d->power || !d->speed) return "combat";
    if (!d->ai_attack || !d->ai_defend) return "AI";
    if (!d->portrait || !d->selection || !d->entrance || !d->victory)
        return "presentation";
    if (!d->poses || !d->pose_count || d->pose_count > 0x7fff || !d->durations)
        return "animation";
    for (unsigned i=0; i<d->pose_count; ++i) {
        const swf_pose *p = d->poses+i;
        if (!d->durations[i] || !p->pens || !p->cells || !p->count ||
            p->count > WF_SPRRAM_SIZE/16) return "pose";
        for (unsigned j=0; j<p->count; ++j)
            if (p->cells[j].tile < 0x10000 || p->cells[j].tile >= 0xe8000)
                return "tile";
    }
    if (!d->moves || !d->move_count) return "moves";
    for (unsigned i=0; i<d->move_count; ++i)
        if (d->moves[i] >= d->pose_count) return "move pose";
    for (size_t i=0; i<r->count; ++i)
        if (r->records[i].person == d->person &&
            r->records[i].configuration == d->configuration) return "duplicate";
    if (r->count == sizeof r->records / sizeof *r->records) return "capacity";
    *handle = ENG_WS_EXT_MAX + (int)r->count;
    r->records[r->count++] = *d;
    return NULL;
}

int swf_admit(const swf_registry *r, int id, eng_obj *out, int x, int y, int side)
{
    const swf_record *d = swf_find(r,id);
    if (!d || !out || (unsigned)x > 32767 || (unsigned)y > 32767 ||
        (unsigned)side > 1) return 0;
    *out = (eng_obj){.active=1, .wrestler=id, .hp=d->hp, .hp_max=d->hp,
        .x=x*65536, .y=y*65536, .z=0x140*65536, .state=ST_STAND,
        .partner=-1, .last_pair=-1, .teammate=-1, .input=-1, .opp=-1,
        .role=side ? RF_SIDE : 0, .facing=side ? 0 : 0x8000};
    return 1;
}
