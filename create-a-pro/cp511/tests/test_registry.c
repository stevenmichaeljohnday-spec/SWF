#include "swf511_registry.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char *fixture =
"1\t0\tax\tArmRestrain\t0\t10\t2\t1\t1\tOriginal/SpriteSheets/s0.png\tApproved/AnimationSheets/s0.png\n"
"1\t0\tax\tArmRestrain\t1\t11\t3\t0.5\t0\tOriginal/SpriteSheets/s0.png\tApproved/AnimationSheets/s0.png\n";
static FILE *source(const char *s) {
 FILE *f=tmpfile(); assert(f);
 assert(fwrite(s,1,strlen(s),f)==strlen(s));rewind(f);return f;
}
static void malformed(const char *s,int expected) {
 swf511_registry r={NULL,0u}; FILE *f=source(s);
 assert(swf511_registry_load(f,&r)==expected);
 assert(r.records==NULL && r.count==0u);fclose(f);
}
int main(int argc,char **argv) {
 swf511_registry r={NULL,0u};swf511_pair_route route={NULL,NULL,0u,0u};
 swf511_independent_proof proof={1u,1u,1u,1u,1u,1u};
 swf511_pair_request req={"ax","ArmRestrain",0u,1u,0u,1u,1u,0u,NULL};
 FILE *f=source(fixture);
 assert(swf511_registry_load(f,&r)==SWF511_OK);fclose(f);
 assert(r.count==2u && swf511_find(&r,"ax","ArmRestrain",0u));
 assert(swf511_prepare_pair(&r,&req,&route)==SWF511_UNVERIFIED);
 assert(route.attacker==NULL && route.receiver==NULL);
 req.proof=&proof;
 assert(swf511_prepare_pair(&r,&req,&route)==SWF511_OK);
 assert(route.attacker->original_sprite_id==10u && route.receiver->original_sprite_id==11u);
 req.royal_rumble_scene=1u;
 assert(swf511_prepare_pair(&r,&req,&route)==SWF511_PROTECTED_SCENE);
 req.royal_rumble_scene=0u;req.attacker_native_slot=1u;
 assert(swf511_prepare_pair(&r,&req,&route)==SWF511_INVALID);
 req.attacker_native_slot=0u;proof.effective_timing_authenticated=0u;
 assert(swf511_prepare_pair(&r,&req,&route)==SWF511_UNVERIFIED);
 swf511_registry_free(&r);
 malformed("1\t0\tax\tX\t0\t1\t1\t1\t1\t../evil\tApproved/f.png\n",SWF511_BAD_MANIFEST);
 malformed("1\t0\tax\tX\t0\t1\t1\tnan\t1\tOriginal/f.png\tApproved/f.png\n",SWF511_BAD_MANIFEST);
 malformed("1\t0\tax\tX\t0\t1\t0\t1\t1\tOriginal/f.png\tApproved/f.png\n",SWF511_BAD_MANIFEST);
 malformed("1\t0\tax\tX\t0\t1\t1\t1\t1\tOriginal/f.png\tApproved/f.png\n"
           "1\t1\tax\tX\t0\t2\t1\t1\t1\tOriginal/f.png\tApproved/f.png\n",SWF511_DUPLICATE);
 if (argc==2) {
  f=fopen(argv[1],"rb");assert(f);
  assert(swf511_registry_load(f,&r)==SWF511_OK);fclose(f);
  assert(r.count==1692u);
  assert(swf511_find(&r,"zacksabre","WeakArmDrag",1u));
  req.actor="zacksabre";req.stem="WeakArmDrag";req.proof=NULL;
  assert(swf511_prepare_pair(&r,&req,&route)==SWF511_UNVERIFIED);
  swf511_registry_free(&r);
 }
 puts("SWF_CP511_REGISTRY_TEST_PASS (reference import and fail-closed move routing)");
 return 0;
}
