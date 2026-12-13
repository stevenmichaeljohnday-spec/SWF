#include "dynamic_packages.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
struct cap_pkg_node { uint32_t id; unsigned char state; void *payload; };
static size_t hash_id(uint32_t id) {
    uint64_t z = (uint64_t)id;
    z ^= z >> 30; z *= UINT64_C(0xbf58476d1ce4e5b9);
    z ^= z >> 27; z *= UINT64_C(0x94d049bb133111eb);
    return (size_t)(z ^ (z >> 31));
}
int cap_pkg_store_init(cap_pkg_store *s, size_t n, cap_pkg_dispose_fn fn, void *ctx) {
    if (!s || !n) return -1;
    memset(s,0,sizeof(*s));
    s->payload_size=n; s->dispose=fn; s->context=ctx;
    s->buckets=calloc(16,sizeof(*s->buckets));
    if (!s->buckets) { memset(s,0,sizeof(*s)); return -1; }
    s->buckets_count=16;return 0;
}
static size_t position(const cap_pkg_store *s,uint32_t id,int *found) {
    size_t mask=s->buckets_count-1,at=hash_id(id)&mask,deleted=SIZE_MAX;
    for(size_t probes=0;probes<s->buckets_count;probes++,at=(at+1)&mask) {
        const cap_pkg_node *e=&s->buckets[at];
        if(e->state==0){*found=0;return deleted!=SIZE_MAX?deleted:at;}
        if(e->state==2){if(deleted==SIZE_MAX)deleted=at;continue;}
        if(e->id==id){*found=1;return at;}
    }
    *found=0;return deleted;
}
void *cap_pkg_store_find(const cap_pkg_store *s,uint32_t id) {
    if(!s||!s->buckets_count||!s->buckets)return NULL;
    int found=0;size_t pos=position(s,id,&found);
    return found?s->buckets[pos].payload:NULL;
}
static int rehash(cap_pkg_store *s,size_t new_count) {
    if(new_count>SIZE_MAX/sizeof(*s->buckets))return -1;
    cap_pkg_node *next=calloc(new_count,sizeof(*next));
    if(!next)return -1;
    size_t mask=new_count-1;
    for(size_t i=0;i<s->buckets_count;i++)if(s->buckets[i].state==1) {
        cap_pkg_node e=s->buckets[i];size_t at=hash_id(e.id)&mask;
        while(next[at].state)at=(at+1)&mask;
        next[at]=e;
    }
    free(s->buckets);s->buckets=next;s->buckets_count=new_count;return 0;
}
void *cap_pkg_store_acquire(cap_pkg_store *s,uint32_t id) {
    if(!s||!s->buckets_count||!s->buckets||!s->payload_size)return NULL;
    void *existing=cap_pkg_store_find(s,id);if(existing)return existing;
    if(s->count>=SIZE_MAX/4)return NULL;
    if(s->count+1>=s->buckets_count-s->buckets_count/4) {
        if(s->buckets_count>SIZE_MAX/2)return NULL;
        if(rehash(s,s->buckets_count*2))return NULL;
    }
    /* No hash-table mutation until the independent payload has allocated. */
    void *payload=calloc(1,s->payload_size);if(!payload)return NULL;
    int found=0;size_t pos=position(s,id,&found);
    if(found||pos==SIZE_MAX){free(payload);return NULL;}
    s->buckets[pos]=(cap_pkg_node){.id=id,.state=1,.payload=payload};
    s->count++;return payload;
}
int cap_pkg_store_remove(cap_pkg_store *s,uint32_t id) {
    if(!s||!s->buckets_count||!s->buckets)return 0;
    int found=0;size_t pos=position(s,id,&found);
    if(!found)return 0;
    cap_pkg_node *e=&s->buckets[pos];
    if(s->dispose)s->dispose(e->payload,s->context);
    free(e->payload);e->payload=NULL;e->state=2;s->count--;return 1;
}
void cap_pkg_store_clear(cap_pkg_store *s) {
    if(!s||!s->buckets)return;
    for(size_t i=0;i<s->buckets_count;i++){
        cap_pkg_node *e=&s->buckets[i];
        if(e->state==1){if(s->dispose)s->dispose(e->payload,s->context);free(e->payload);}
        memset(e,0,sizeof(*e));
    }
    s->count=0;
}
void cap_pkg_store_destroy(cap_pkg_store *s) {
    if(!s)return;
    cap_pkg_store_clear(s);free(s->buckets);memset(s,0,sizeof(*s));
}
size_t cap_pkg_store_count(const cap_pkg_store *s){return s?s->count:0;}
size_t cap_pkg_store_index_bytes(const cap_pkg_store *s){
    return s?s->buckets_count*sizeof(cap_pkg_node):0;
}
