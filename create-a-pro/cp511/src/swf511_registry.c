#include "swf511_registry.h"
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static int word(const char *s,size_t max) {
    size_t n=0;
    if (!s || !*s) return 0;
    while (s[n]) {
        unsigned char c=(unsigned char)s[n];
        if (!(isalnum(c)||c=='_'||c=='-') || ++n>=max) return 0;
    }
    return 1;
}
static int safe_path(const char *s) {
    size_t n=0;
    if (!s || !*s || *s=='/' || *s=='\\') return 0;
    while (s[n]) {
        unsigned char c=(unsigned char)s[n];
        if (!(isalnum(c)||c=='_'||c=='-'||c=='/'||c=='.') || ++n>=SWF511_PATH_MAX) return 0;
    }
    return strstr(s,"..") == NULL && strstr(s,"//") == NULL;
}
static int uint_field(const char *s,uint32_t *n) {
    unsigned long x;char *end=NULL;
    if (!s || !*s || !isdigit((unsigned char)*s)) return 0;
    errno=0;x=strtoul(s,&end,10);
    if (errno || !end || *end || x>UINT32_MAX) return 0;
    *n=(uint32_t)x;return 1;
}
static int split(char *line,char **fields,size_t count) {
    size_t i;char *p=line;
    for (i=0;i<count;i++) {
        char *tab;
        fields[i]=p;
        if (i+1u==count) return strchr(p,'\t')==NULL;
        tab=strchr(p,'\t');if (!tab) return 0;
        *tab='\0';p=tab+1;
    }
    return 0;
}
static int read_ref(char *line,swf511_reference *r) {
    char *f[11],*end=NULL;uint32_t version=0,lane=0,unit=0;
    if (!split(line,f,11u) || !uint_field(f[0],&version) || version!=SWF511_MANIFEST_VERSION ||
        !uint_field(f[1],&r->candidate_index) || !word(f[2],SWF511_ACTOR_MAX) ||
        !word(f[3],SWF511_STEM_MAX) || !uint_field(f[4],&lane) || lane>1u ||
        !uint_field(f[5],&r->original_sprite_id) || !uint_field(f[6],&r->frame_count) ||
        r->frame_count==0u || !uint_field(f[8],&unit) || unit>1u ||
        !safe_path(f[9]) || !safe_path(f[10])) return 0;
    errno=0;r->source_authored_rate=strtod(f[7],&end);
    if (errno || end==f[7] || *end || !isfinite(r->source_authored_rate) ||
        r->source_authored_rate<0.0) return 0;
    r->lane=(uint8_t)lane;r->rate_unit=(uint8_t)unit;
    (void)strcpy(r->actor,f[2]);(void)strcpy(r->stem,f[3]);
    (void)strcpy(r->original,f[9]);(void)strcpy(r->approved,f[10]);
    return 1;
}
void swf511_registry_free(swf511_registry *registry) {
    if (registry) {free(registry->records);registry->records=NULL;registry->count=0u;}
}
int swf511_registry_load(FILE *input,swf511_registry *out) {
    swf511_registry temporary={NULL,0u};size_t cap=0u;char line[SWF511_LINE_MAX];
    if (!input || !out || out->records || out->count) return SWF511_INVALID;
    while (fgets(line,sizeof(line),input)) {
        size_t len=strlen(line),i;swf511_reference r;
        if (!len || (line[len-1u]!='\n' && !feof(input))) goto bad;
        if (line[len-1u]=='\n') line[--len]='\0';
        if (len && line[len-1u]=='\r') line[--len]='\0';
        if (!len || !read_ref(line,&r)) goto bad;
        for (i=0;i<temporary.count;i++)
            if (!strcmp(temporary.records[i].actor,r.actor) &&
                !strcmp(temporary.records[i].stem,r.stem) &&
                temporary.records[i].lane==r.lane) {
                swf511_registry_free(&temporary);return SWF511_DUPLICATE;
            }
        if (temporary.count==cap) {
            size_t next=cap?cap*2u:64u;swf511_reference *p;
            if (next<cap || next>SIZE_MAX/sizeof(*p)) goto bad;
            p=(swf511_reference *)realloc(temporary.records,next*sizeof(*p));
            if (!p) goto bad;
            cap=next;temporary.records=p;
        }
        temporary.records[temporary.count++]=r;
    }
    if (ferror(input) || !temporary.count) goto bad;
    *out=temporary;return SWF511_OK;
bad:
    swf511_registry_free(&temporary);return SWF511_BAD_MANIFEST;
}
const swf511_reference *swf511_find(const swf511_registry *r,const char *actor,
                                     const char *stem,uint8_t lane) {
    size_t i;
    if (!r || !actor || !stem || lane>1u) return NULL;
    for (i=0;i<r->count;i++)
        if (r->records[i].lane==lane && !strcmp(r->records[i].actor,actor) &&
            !strcmp(r->records[i].stem,stem)) return &r->records[i];
    return NULL;
}
int swf511_prepare_pair(const swf511_registry *r,const swf511_pair_request *q,
                        swf511_pair_route *out) {
    swf511_pair_route tmp;const swf511_independent_proof *p;
    if (!r || !q || !out || !q->actor || !q->stem) return SWF511_INVALID;
    if (q->royal_rumble_scene) return SWF511_PROTECTED_SCENE;
    if (!q->explicit_opt_in || q->attacker_native_slot>=SWF511_MAX_NATIVE_SLOTS ||
        q->receiver_native_slot>=SWF511_MAX_NATIVE_SLOTS ||
        q->attacker_native_slot==q->receiver_native_slot ||
        q->attacker_lane>1u || q->receiver_lane>1u ||
        q->attacker_lane==q->receiver_lane) return SWF511_INVALID;
    tmp.attacker=swf511_find(r,q->actor,q->stem,q->attacker_lane);
    tmp.receiver=swf511_find(r,q->actor,q->stem,q->receiver_lane);
    if (!tmp.attacker || !tmp.receiver) return SWF511_NOT_FOUND;
    p=q->proof;
    if (!p || !p->attacker_role_authenticated || !p->receiver_role_authenticated ||
        !p->contact_release_authenticated || !p->effective_timing_authenticated ||
        !p->relative_positions_authenticated || !p->engine_scene_authenticated)
        return SWF511_UNVERIFIED;
    tmp.attacker_native_slot=q->attacker_native_slot;
    tmp.receiver_native_slot=q->receiver_native_slot;
    *out=tmp;return SWF511_OK;
}
