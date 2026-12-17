#include "live.h"
#include "geometry.h"

static int supported(unsigned move)
{
    return move==0 || move==0x72; /* shared jab and kick handlers */
}

const char *swf_live_singles(swf_match *match, eng_state *st, const swf_registry *r,
                             const swf_lineup *l, const swf_policy *policy, size_t n)
{
    swf_match bindings={0};
    if (!match || !st || !l || !policy || l->format!=SWF_TEAMS || l->count!=2 ||
        l->first_team!=1) return "expected two independent singles picks";
    swf_staging stage;
    const char *error=swf_stage(r,l,&stage);
    if (error) return error;
    if (stage.objects[0].wrestler==stage.objects[2].wrestler)
        return "duplicate identity and configuration";
    for (int i=0;i<=2;i+=2) {
        eng_obj *o=&stage.objects[i];
        const swf_record *d=swf_find(r,o->wrestler);
        if (!d) return "missing definition";
        const swf_policy *p=NULL;
        for (size_t j=0;j<n;j++) {
            if (policy[j].person!=d->person || policy[j].configuration!=d->configuration)
                continue;
            if (p) return "ambiguous combat policy";
            p=&policy[j];
        }
        if (!p || !supported(p->primary) || !supported(p->secondary) ||
            p->primary==p->secondary) return "missing or invalid strikes";
        if (!p->run || p->run>255 || d->speed>255 || d->reach>32767 ||
            !swf_geometry_valid(d->reach,d->radius,d->height_mm) || d->ai_attack<3 || d->ai_attack>65535 ||
            d->ai_defend>255 || !p->recovery_frames || p->recovery_frames>65535)
            return "invalid movement or AI policy";
        bindings.actors[i]=(swf_actor){o->wrestler,d->speed,p->run,d->reach,d->radius,
            d->ai_attack,d->ai_defend,p->recovery_frames,p->primary,p->secondary,
            d->height_mm,d->weight_g};
        o->opp=2-i;
    }
    *match=bindings;
    *st=(eng_state){.cam_x=0x1e0,.cam_y=0x230};
    st->obj[0]=stage.objects[0];
    st->obj[2]=stage.objects[2];
    return NULL;
}
