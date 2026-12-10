#include "wg_camera.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define X(n) ((int32_t)(n)*65536)
int main(void){
    wg_camera_actor a[WG_CAMERA_CAP];memset(a,0,sizeof a);
    wg_camera_focus f=wg_camera_choose(a,12,400,320,1120,4);
    assert(f.target_x==400&&f.chosen_ring==-1);
    a[0]=(wg_camera_actor){X(230),-1,0,0,1};
    a[1]=(wg_camera_actor){X(250),-1,0,1,1};
    a[2]=(wg_camera_actor){X(850),-1,1,0,1};
    f=wg_camera_choose(a,12,400,320,1120,4);
    assert(f.chosen_ring==0&&f.active==2&&f.engaged==0&&f.target_x==396);
    a[3]=(wg_camera_actor){X(870),-1,1,1,1};
    /* Equal two-ring occupancy: preserve already visible ring. */
    f=wg_camera_choose(a,12,690,320,1120,4);
    assert(f.chosen_ring==1&&f.target_x==694);
    /* A committed move in ring A should overcome a similar idle crowd. */
    a[0].partner=1;a[0].state=2;
    a[1].partner=0;a[1].state=2;
    f=wg_camera_choose(a,12,690,320,1120,4);
    assert(f.chosen_ring==0&&f.engaged==2&&f.target_x==686);
    /* No illegal camera overshoot at world limits. */
    f=wg_camera_choose(a,12,0,320,1120,4);
    assert(f.target_x>=0&&f.target_x<=4);
    a[0].state=0;a[1].state=0;
    f=wg_camera_choose(a,12,800,320,1120,4);
    assert(f.chosen_ring==1&&f.target_x<=800&&f.target_x>=796);
    assert(wg_camera_choose(NULL,12,900,320,1120,4).target_x==800);
    puts("CP357 camera occupancy, engagement, hysteresis and clamping PASS");
    return 0;
}
