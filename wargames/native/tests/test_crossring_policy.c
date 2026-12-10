#include <assert.h>
#include <stdio.h>
#include "wg_crossring.h"
int main(void){
  wg_arena arena;wg_init_arena(&arena);
  assert(wg_crossring_eligible(&arena,WG_LEFT,529,348,0x8000,48));
  assert(!wg_crossring_eligible(&arena,WG_LEFT,529,348,0,48));
  assert(wg_crossring_eligible(&arena,WG_RIGHT,598,348,0,48));
  assert(!wg_crossring_eligible(&arena,WG_RIGHT,598,348,0x8000,48));
  assert(!wg_crossring_eligible(&arena,WG_LEFT,452,348,0x8000,48));
  assert(!wg_crossring_eligible(&arena,WG_LEFT,529,200,0x8000,48));
  assert(!wg_crossring_eligible(&arena,2,529,348,0,48));
  assert(wg_crossring_pose(WG_CLIMB,0,16,WG_RIGHT)==(0x66|0x8000));
  assert(wg_crossring_pose(WG_CLIMB,9,16,WG_LEFT)==0x67);
  assert(wg_crossring_pose(WG_AIRBORNE,0,20,WG_LEFT)==0x13);
  assert(wg_crossring_pose(WG_AIRBORNE,16,20,WG_RIGHT)==(0x12|0x8000));
  puts("CP353 move direction, seam geometry, real stock pose selection: PASS");
  return 0;
}
