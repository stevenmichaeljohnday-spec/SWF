#include "cap0_runtime.h"
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static void certify(cap0_wrestler *w) {
 assert(cap0_set_sprite(w,"verified/actor.tiles",128)==CAP0_SUCCESS);
 w->assets.animation_mapped=true;
 w->assets.collision_verified=true;
 w->assets.visually_certified=true;
 w->combat.animation_flags=CAP_COMPLETE_FLAGS;
 assert(cap0_validate(w,true)==CAP0_SUCCESS);
}
int main(void) {
 cap0_wrestler storage[3], *new_actor=NULL,*stock=NULL,*clone=NULL;
 cap0_registry profiles;
 assert(cap0_registry_init(&profiles,storage,3)==CAP0_SUCCESS);
 assert(cap0_spawn(&profiles,100,"Independent",&new_actor)==CAP0_SUCCESS);
 new_actor->combat.input_to_move[17]=99;
 new_actor->physique.walk_x_permille=1400;
 new_actor->physique.run_permille=1500;
 new_actor->physique.stamina_permille=1250;
 cap0_rt_binding bindings[44],preview_storage[16];
 cap0_runtime production,preview;
 assert(cap0_runtime_init(&production,bindings,44,false)==CAP0_RT_OK);
 assert(cap0_runtime_init(&preview,preview_storage,16,true)==CAP0_RT_OK);
 assert(cap0_runtime_bind(&production,12,100,new_actor,3,CAP0_RT_MOVES|CAP0_RT_STATS)
        ==CAP0_RT_UNCERTIFIED);
 assert(!cap0_runtime_at(&production,12));
 assert(cap0_runtime_bind(&preview,12,100,new_actor,3,CAP0_RT_MOVES)
        ==CAP0_RT_OK);
 unsigned mv=700;
 assert(cap0_runtime_move_override(&preview,12,17,&mv)==1 && mv==99);
 cap0_native_attach(&preview);
 mv=700;assert(!cap0_native_move_override(12,17,&mv) && mv==700);
 certify(new_actor);
 assert(cap0_runtime_bind(&production,12,100,new_actor,3,
                          CAP0_RT_MOVES|CAP0_RT_STATS)==CAP0_RT_OK);
 assert(cap0_runtime_at(&production,12)->certified);
 assert(cap0_runtime_at(&production,12)->config_id==100);
 unsigned value=666;
 assert(!cap0_runtime_move_override(&production,0,17,&value) && value==666);
 assert(cap0_runtime_move_override(&production,12,17,&value) && value==99);
 assert(!cap0_runtime_move_override(&production,12,64,&value));
 assert(!cap0_runtime_move_override(&production,12,17,NULL));
 int base=-1;
 assert(cap0_runtime_base_override(&production,12,&base) && base==3);
 assert(!cap0_runtime_base_override(&production,0,&base));
 int stat=-1;
 assert(cap0_runtime_stat_override(&production,12,"walk",27,&stat)&&stat==38);
 assert(cap0_runtime_stat_override(&production,12,"run",32,&stat)&&stat==48);
 assert(cap0_runtime_stat_override(&production,12,"hp",160,&stat)&&stat==200);
 assert(!cap0_runtime_stat_override(&production,12,"grapple",12,&stat));
 assert(!cap0_runtime_stat_override(&production,0,"walk",27,&stat));
 new_actor->combat.input_to_move[17]=7;
 new_actor->physique.walk_x_permille=2000;
 assert(cap0_runtime_move_override(&production,12,17,&value)&&value==99);
 assert(cap0_runtime_stat_override(&production,12,"walk",27,&stat)&&stat==38);
 cap0_native_attach(&production);
 assert(cap0_native_move_override(12,17,&value)&&value==99);
 assert(cap0_native_stat_override(12,"run",32,&stat)&&stat==48);
 assert(cap0_native_base_override(12,&base)&&base==3);
 cap0_native_detach();
 value=555;assert(!cap0_native_move_override(12,17,&value)&&value==555);
 /* One original stock wrestler: existing package data is used by default.
  * An opt-in overlay must be a matching stock snapshot and ROM row. */
 uint8_t moves[CAP0_MOVE_SLOTS];
 for(size_t i=0;i<CAP0_MOVE_SLOTS;i++)moves[i]=(uint8_t)i;
 assert(cap0_import_stock(&profiles,3,"Original",moves,&stock)==CAP0_SUCCESS);
 assert(cap0_runtime_bind(&production,3,3,stock,3,CAP0_RT_MOVES)
        ==CAP0_RT_UNCERTIFIED);
 certify(stock);
 assert(cap0_runtime_bind(&production,3,3,stock,5,CAP0_RT_MOVES)
        ==CAP0_RT_STOCK_GUARD);
 assert(cap0_runtime_bind(&production,3,3,new_actor,3,CAP0_RT_MOVES)
        ==CAP0_RT_STOCK_GUARD);
 assert(cap0_runtime_bind(&production,3,3,stock,3,CAP0_RT_MOVES)
        ==CAP0_RT_OK);
 assert(cap0_runtime_move_override(&production,3,17,&value)&&value==17);
 assert(!cap0_runtime_base_override(&production,3,&base));
 assert(cap0_duplicate_as(&profiles,3,200,"Stock Alternative",&clone)==CAP0_SUCCESS);
 certify(clone);
 assert(cap0_runtime_bind(&production,13,200,clone,3,CAP0_RT_MOVES)
        ==CAP0_RT_OK);
 assert(cap0_runtime_at(&production,13)->wrestler.parent_id==3);
 assert(cap0_runtime_move_override(&production,13,17,&value)&&value==17);
 assert(cap0_runtime_bind(&production,13,200,clone,3,CAP0_RT_MOVES)
        ==CAP0_RT_OCCUPIED);
 assert(cap0_runtime_bind(&production,14,201,clone,12,CAP0_RT_MOVES)
        ==CAP0_RT_INVALID);
 assert(cap0_runtime_bind(&production,14,201,clone,0,0)
        ==CAP0_RT_INVALID);
 assert(cap0_runtime_unbind(&production,12)==CAP0_RT_OK);
 value=555;assert(!cap0_runtime_move_override(&production,12,17,&value)&&value==555);
 assert(!cap0_runtime_at(&production,12));
 assert(cap0_runtime_unbind(&production,12)==CAP0_RT_NOT_FOUND);
 assert(cap0_runtime_unbind(&production,44)==CAP0_RT_RANGE);
 assert(cap0_runtime_bind(&production,44,123,clone,0,CAP0_RT_MOVES)
        ==CAP0_RT_RANGE);
 assert(cap0_runtime_bind(&production,14,CAP0_ID_NONE,clone,0,CAP0_RT_MOVES)
        ==CAP0_RT_INVALID);
 assert(cap0_runtime_stat_override(&production,3,"walk",30,&stat)==0);
 assert(cap0_runtime_stat_override(&production,13,"walk",INT_MAX,&stat)==0);
 puts("CP388 CAP0: native move/stat/base hooks, stock preservation, fail-closed gate PASS");
 return 0;
}
