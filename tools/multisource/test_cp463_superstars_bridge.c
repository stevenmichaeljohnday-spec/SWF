#include "cp463_superstars_bridge.h"
#include "wf1989_registry.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){
 swf463_catalog *cat=calloc(1,sizeof(*cat));assert(cat);
 assert(swf463_load_superstars_registry(cat)==0);
 assert(cat->master_count==8&&cat->config_count==8);
 assert(swf463_load_superstars_registry(cat)==-1);
 for(unsigned i=0;i<8;i++){
  const char *name=NULL;
  assert(swf463_lookup_config(cat,1989,19890020+i,&name)==0);
  assert(name&&strcmp(name,cat->masters[i].canonical_key)==0);
  const wf1989_roster_entry *source=wf1989_find_config(19890020+i);
  assert(source&&source->performer_id==cat->configs[i].source_performer_id);
  /* No pose-only entry can become playable by creating an identity alias. */
  assert(!wf1989_releasable(source));
 }
 assert(cat->masters[1].original_1991_roster_member);
 assert(cat->masters[3].original_1991_roster_member);
 assert(cat->masters[4].original_1991_roster_member);
 assert(cat->masters[7].original_1991_roster_member);
 assert(!cat->masters[5].original_1991_roster_member);
 assert(!cat->masters[6].original_1991_roster_member);
 free(cat);
 puts("CP463 PASS: real eight-person 1989 registry linked to canonical identities; all native release gates held");
 return 0;
}
