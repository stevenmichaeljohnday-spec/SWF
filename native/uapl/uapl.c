#include "uapl.h"
#include <string.h>
static int present(const char *s){return s&&*s;}
static int same(const char *a,const char *b){return present(a)&&present(b)&&strcmp(a,b)==0;}
static int match(const char *a,const char *b){return !present(a)||same(a,b);}
static int owned(uapl_kind k){return k==UAPL_MUSIC||k==UAPL_ENTRANCE_ART||k==UAPL_CREST||k==UAPL_SELECT||k==UAPL_HUD||k==UAPL_RING_NAME||k==UAPL_VICTORY_NAME||k==UAPL_COMMENT_NAME||k==UAPL_SPECIAL_AUDIO;}
static int name(uapl_kind k){return k==UAPL_RING_NAME||k==UAPL_VICTORY_NAME||k==UAPL_COMMENT_NAME;}
static int banked(uapl_kind k){return name(k)||k==UAPL_RING_PHRASE||k==UAPL_COMMENT_CALL||k==UAPL_REFEREE;}
static int call(uapl_kind k){return k==UAPL_RING_NAME||k==UAPL_VICTORY_NAME;}
unsigned uapl_ceremony_ticks(double s){return s>0&&s<=10 ? (unsigned)(s*57.44485294+0.5) : 48;}
static uapl_result fallback(uapl_kind k){return (uapl_result){name(k)||k==UAPL_NARRATIVE?UAPL_SILENT:owned(k)?UAPL_KEEP_CURRENT:UAPL_KEEP_NATIVE,0,call(k)?48:0};}
/* Deterministic precedence: scenario > event > programme > arena > promotion > year > era;
 * identity/gimmick then match/championship/bank break ties; equal specificity conflicts. */
static unsigned score(const uapl_request *a){const uapl_context *c=&a->context;
 return (!!present(c->scenario)<<11)| (!!present(c->event)<<10)| (!!present(c->programme)<<9)|
 (!!present(c->arena)<<8)| (!!present(c->promotion)<<7)| (!!c->year<<6)| (!!present(c->era)<<5)|
 (!!present(a->gimmick)<<4)| (!!present(c->championship)<<3)| (!!present(c->match_type)<<2)|
 (!!present(c->voice_bank)<<1)| !!present(a->identity);}
uapl_result uapl_resolve(const uapl_entry *rows,size_t n,const uapl_request *r){
 if(!r)return (uapl_result){UAPL_CONFLICT,0,0};
 uapl_result out=fallback(r->kind);unsigned best=0;int found=0;
 if(!present(r->key)||(!rows&&n)||(owned(r->kind)&&!present(r->identity)))return out;
 for(size_t i=0;i<n;i++){const uapl_entry *e=rows+i;const uapl_request *a=&e->match;const uapl_context *x=&a->context,*y=&r->context;
 if(!e->approved||!present(e->asset_key)||a->kind!=r->kind||!same(a->key,r->key))continue;
 if(owned(r->kind)&&!same(a->identity,r->identity))continue;
 if(banked(r->kind)&&!same(x->voice_bank,y->voice_bank))continue;
 if(r->kind==UAPL_NARRATIVE&&(!same(x->scenario,y->scenario)||!present(x->scenario)))continue;
 if(!match(a->identity,r->identity)||!match(a->gimmick,r->gimmick)||!match(x->promotion,y->promotion)||!match(x->era,y->era)||!match(x->arena,y->arena)||!match(x->programme,y->programme)||!match(x->event,y->event)||!match(x->match_type,y->match_type)||!match(x->championship,y->championship)||!match(x->scenario,y->scenario)||!match(x->voice_bank,y->voice_bank)||(x->year&&x->year!=y->year))continue;
 unsigned s=score(a);if(!found||s>best){best=s;found=1;out=(uapl_result){UAPL_ASSET,e->asset_key,e->ticks};}
 else if(s==best){out=(uapl_result){UAPL_CONFLICT,0,call(r->kind)?48:0};}
 }
 return out;
}
