#include "savage_player.h"
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
int main(void) {
    savage_player p={0};
    savage_draw_command d={0};
    assert(savage_player_set_track(&p,7,8502,1,1,true)==SAVAGE_PLAYER_NOT_BOUND);
    assert(savage_player_bind(&p,0,8502,1)==SAVAGE_PLAYER_INVALID);
    assert(savage_player_bind(&p,7,8502,0)==SAVAGE_PLAYER_INVALID);
    assert(savage_player_bind(&p,7,8502,11)==SAVAGE_PLAYER_OK);
    assert(savage_player_advance(&p,7,8502,11)==SAVAGE_PLAYER_UNKNOWN_TRACK);
    assert(savage_player_preview_draw(&p,7,8502,11,160,210,&d)==SAVAGE_PLAYER_UNKNOWN_TRACK);
    assert(savage_player_set_track(&p,7,8502,10,1,true)==SAVAGE_PLAYER_STALE);
    assert(savage_player_set_track(&p,7,8502,11,999999,true)==SAVAGE_PLAYER_UNKNOWN_TRACK);
    assert(savage_player_set_track(&p,7,8502,11,1,true)==SAVAGE_PLAYER_OK);
    for(size_t i=0;i<100003;i++) {
       assert(p.frame==i%4);
       assert(savage_player_preview_draw(&p,7,8502,11,160,210,&d)==SAVAGE_PLAYER_OK);
       assert(d.animation_id==1 && d.frame==i%4 && d.draw_width>0);
       assert(savage_player_advance(&p,7,8502,11)==SAVAGE_PLAYER_OK);
    }
    assert(savage_player_set_track(&p,7,8502,11,41,false)==SAVAGE_PLAYER_OK);
    assert(savage_player_advance(&p,7,8502,11)==SAVAGE_PLAYER_OK);
    assert(p.frame==1);
    for(int i=0;i<20;i++) assert(savage_player_advance(&p,7,8502,11)==SAVAGE_PLAYER_OK);
    assert(p.frame==1);
    assert(savage_player_preview_draw(&p,7,8502,11,INT32_MIN,210,&d)==SAVAGE_PLAYER_INVALID);
    assert(savage_player_preview_draw(&p,7,8502,11,160,INT32_MIN,&d)==SAVAGE_PLAYER_INVALID);
    assert(savage_player_preview_draw(&p,7,8502,12,160,210,&d)==SAVAGE_PLAYER_STALE);
    assert(savage_player_reset(&p)==SAVAGE_PLAYER_OK);
    assert(savage_player_advance(&p,7,8502,11)==SAVAGE_PLAYER_NOT_BOUND);
    assert(savage_player_bind(&p,7,8503,12)==SAVAGE_PLAYER_OK);
    assert(savage_player_set_track(&p,7,8503,12,55,true)==SAVAGE_PLAYER_OK);
    assert(savage_player_preview_draw(&p,7,8503,12,160,210,&d)==SAVAGE_PLAYER_OK);
    assert(strcmp(d.asset_filename,"Randy Savage Taunt(1).sst")==0);
    puts("CP402 Savage native playback staging: source tracks, 41% geometry, stale-generation guard, 100003-frame stress PASS");
    return 0;
}
