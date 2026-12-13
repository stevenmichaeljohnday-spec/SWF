#include "dynamic_packages.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {uint64_t identity; char name[32]; uint8_t moves[64]; unsigned marked;} fake_pkg;
static size_t destroys=0;
static void disposed(void *ptr,void *context){
    fake_pkg *p=(fake_pkg*)ptr;size_t *counter=(size_t*)context;
    assert(p->marked==0xCA9u);++(*counter);
}
int main(void) {
    cap_pkg_store db={0};
    assert(cap_pkg_store_init(NULL,sizeof(fake_pkg),disposed,&destroys)!=0);
    assert(cap_pkg_store_init(&db,0,disposed,&destroys)!=0);
    assert(cap_pkg_store_init(&db,sizeof(fake_pkg),disposed,&destroys)==0);
    assert(cap_pkg_store_count(&db)==0);
    fake_pkg *stock[12];
    for(uint32_t i=0;i<12;i++){
        stock[i]=cap_pkg_store_acquire(&db,i);
        assert(stock[i]);stock[i]->identity=i;stock[i]->marked=0xCA9;
        stock[i]->moves[0]=(uint8_t)i;
    }
    const unsigned N=10000;
    for(uint32_t i=0;i<N;i++) {
        uint32_t id=1000000u+i*7u;
        fake_pkg *p=cap_pkg_store_acquire(&db,id);
        assert(p);p->identity=(uint64_t)id;p->marked=0xCA9;
        p->moves[0]=(uint8_t)(i&255u);
        assert(cap_pkg_store_find(&db,id)==p);
    }
    assert(cap_pkg_store_count(&db)==N+12);
    assert(cap_pkg_store_find(&db,44)==NULL);
    assert(cap_pkg_store_find(&db,1000000u+9999u*7u)!=NULL);
    for(uint32_t i=0;i<12;i++){
        assert(cap_pkg_store_find(&db,i)==stock[i]);
        assert(stock[i]->moves[0]==i);
    }
    fake_pkg *last=cap_pkg_store_acquire(&db,UINT32_MAX);
    assert(last);last->marked=0xCA9;last->identity=UINT32_MAX;
    assert(cap_pkg_store_acquire(&db,UINT32_MAX)==last);
    assert(cap_pkg_store_count(&db)==N+13);
    for(uint32_t i=0;i<N;i+=2){
        assert(cap_pkg_store_remove(&db,1000000u+i*7u)==1);
        assert(cap_pkg_store_remove(&db,1000000u+i*7u)==0);
    }
    assert(cap_pkg_store_count(&db)==N/2+13);
    for(uint32_t i=0;i<N;i+=2){
        fake_pkg *p=cap_pkg_store_acquire(&db,1000000u+i*7u);
        assert(p);assert(p->marked==0);p->marked=0xCA9;
    }
    assert(cap_pkg_store_count(&db)==N+13);
    assert(cap_pkg_store_remove(&db,UINT32_MAX)==1);
    assert(cap_pkg_store_find(&db,UINT32_MAX)==NULL);
    printf("CP389: 10,000 sparse packages; 12 stable originals; index %zu bytes PASS\n",cap_pkg_store_index_bytes(&db));
    cap_pkg_store_clear(&db);
    assert(cap_pkg_store_count(&db)==0);
    assert(destroys==N/2+N+13);
    assert(cap_pkg_store_acquire(&db,17)!=NULL);
    ((fake_pkg*)cap_pkg_store_find(&db,17))->marked=0xCA9;
    cap_pkg_store_destroy(&db);
    assert(destroys==N/2+N+14);
    assert(cap_pkg_store_count(&db)==0);
    assert(cap_pkg_store_find(&db,17)==NULL);
    puts("CP389: lifecycle, tombstones, no alias, cleanup and overflow safeguards PASS");
    return 0;
}
