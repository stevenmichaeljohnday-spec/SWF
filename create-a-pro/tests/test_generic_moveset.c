#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "../generic_moveset.h"
int main(void) { assert(sizeof(cap_generic_move_map)==64); assert(cap_generic_move_map[0]==0 && cap_generic_move_map[1]==114); assert(cap_generic_move_map[15]==8 && cap_generic_move_map[16]==72); assert(cap_generic_move_map[24]==41 && cap_generic_move_map[28]==23); assert(cap_generic_move_map[48]==28 && cap_generic_move_map[49]==29); assert(cap_generic_move_map[57]==57 && cap_generic_move_map[63]==255); puts("CP381 template PASS"); return 0; }
