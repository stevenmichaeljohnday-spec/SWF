#include "cap0_match_ids.h"
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
int main(void){
 cap0_match_actor slots[12];cap0_match_session s;
 assert(cap0_match_init(NULL,slots,12)==CAP0_MATCH_NULL);
 assert(cap0_match_init(&s,slots,12)==CAP0_MATCH_OK);
 for(unsigned i=0;i<12;i++)assert(cap0_match_resolve(&s,i,(int)i)==(int)i);
 cap0_match_ticket a,b;
 assert(cap0_match_bind(&s,0,UINT64_C(0x100000001),8502,4096,&a)==CAP0_MATCH_OK);
 assert(cap0_match_count(&s)==1);
 assert(cap0_match_resolve(&s,0,0)==4096);
 assert(cap0_match_get(&s,a)->performer_id==UINT64_C(0x100000001));
 assert(cap0_match_get(&s,a)->config_id==8502);
 assert(cap0_match_bind(&s,2,UINT64_C(0x100000001),8502,4096,&b)==CAP0_MATCH_OK);
 assert(cap0_match_bind(&s,6,2,8502,4096,NULL)==CAP0_MATCH_ALIAS);
 assert(cap0_match_bind(&s,6,UINT64_C(0x100000001),8502,300,NULL)==CAP0_MATCH_ALIAS);
 assert(cap0_match_bind(&s,3,3,8503,4096,NULL)==CAP0_MATCH_ALIAS);
 assert(cap0_match_bind(&s,3,3,8503,4097,&b)==CAP0_MATCH_OK);
 assert(cap0_match_bind(&s,3,3,8503,5000,NULL)==CAP0_MATCH_OCCUPIED);
 assert(cap0_match_bind(&s,12,3,8503,5000,NULL)==CAP0_MATCH_RANGE);
 assert(cap0_match_bind(&s,4,3,8504,INT_MAX,NULL)==CAP0_MATCH_OK);
 assert(cap0_match_bind(&s,5,3,8503,0,NULL)==CAP0_MATCH_INVALID);
 assert(cap0_match_bind(&s,5,3,0,300,NULL)==CAP0_MATCH_INVALID);
 assert(cap0_match_bind(&s,5,UINT64_MAX,8503,300,NULL)==CAP0_MATCH_INVALID);
 cap0_native_match_attach(&s);
 assert(cap0_native_actor_resolve(0,0)==4096);
 assert(cap0_native_actor_resolve(1,2)==2);
 assert(cap0_native_actor_resolve(3,1)==4097);
 cap0_native_match_detach();
 assert(cap0_native_actor_resolve(0,0)==0);
 assert(cap0_match_unbind(&s,a)==CAP0_MATCH_OK);
 assert(!cap0_match_get(&s,a));
 assert(cap0_match_unbind(&s,a)==CAP0_MATCH_NOT_FOUND);
 cap0_match_ticket renewal;
 assert(cap0_match_bind(&s,0,UINT64_C(0x100000001),9901,100,&renewal)==CAP0_MATCH_OK);
 assert(renewal.generation!=a.generation);
 assert(cap0_match_unbind(&s,a)==CAP0_MATCH_STALE);
 assert(cap0_match_resolve(&s,0,0)==100);
 for(unsigned i=0;i<10000;i++){
  assert(cap0_match_unbind(&s,renewal)==CAP0_MATCH_OK);
  assert(cap0_match_bind(&s,0,42,(uint32_t)(i+20000),100,&renewal)==CAP0_MATCH_OK);
 }
 assert(cap0_match_resolve(&s,0,0)==100);
 cap0_match_end(&s);
 assert(cap0_match_count(&s)==0);
 for(unsigned i=0;i<12;i++)assert(cap0_match_resolve(&s,i,(int)i)==(int)i);
 assert(!cap0_match_get(&s,renewal));
 cap0_native_match_attach(&s);
 assert(cap0_native_actor_resolve(0,0)==0);
 cap0_native_match_detach();
 puts("CP390 PASS: 12 active actor slots; independent 64-bit performer, config and package IDs; 10000 swaps; stock untouched");
 return 0;
}
