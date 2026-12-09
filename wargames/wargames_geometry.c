#include "wargames_geometry.h"
#include <string.h>
#define FIX(x) ((int32_t)(x)*65536)
static int iabs(int v){return v<0?-v:v;}
static int clamp(int v,int lo,int hi){return v<lo?lo:(v>hi?hi:v);}
void wg_init_arena(wg_arena *g){
 *g=(wg_arena){1120,512,272,432,556,564,80,1040,284,414,16,20};
}
void wg_place(wg_actor *a,int ring,int x,int y){
 memset(a,0,sizeof *a);a->ring=ring?WG_RIGHT:WG_LEFT;
 a->x=FIX(x);a->y=FIX(y);a->crossing_to=a->ring;
}
static int can_cross(const wg_actor*a,const wg_arena*g,int to,int reach){
 int x=a->x>>16,y=a->y>>16;
 if(a->transit||to<0||to>1||to==a->ring)return 0;
 if(y<g->transition_top||y>g->transition_bottom)return 0;
 if(a->ring==WG_LEFT&&to==WG_RIGHT)return iabs(x-g->inner_left)<=reach;
 if(a->ring==WG_RIGHT&&to==WG_LEFT)return iabs(x-g->inner_right)<=reach;
 return 0;
}
static int start(wg_actor*a,const wg_arena*g,int to,int duration,int kind){
 a->transit=kind?WG_AIRBORNE:WG_CLIMB;a->crossing_to=(uint8_t)to;
 a->ticks=0;a->duration=(uint8_t)duration;a->start_x=a->x;
 a->end_x=FIX(to==WG_RIGHT?g->inner_right+34:g->inner_left-34);
 a->impact_kind=(uint8_t)kind;a->vx=0;a->vy=0;return 1;
}
int wg_try_climb(wg_actor*a,const wg_arena*g,int to){
 if(!a||!g||!can_cross(a,g,to,38))return 0;
 return start(a,g,to,g->climb_frames,0);
}
int wg_try_impact(wg_actor*a,const wg_arena*g,int to,wg_impact kind){
 if(!a||!g||kind<WG_CLOTHESLINE||kind>WG_BACKDROP||
 !can_cross(a,g,to,58))return 0;
 return start(a,g,to,g->airborne_frames,kind);
}
void wg_tick(wg_actor*a,const wg_arena*g){
 if(!a||!g)return;
 if(a->transit){
  int64_t t;
  if(++a->ticks>=a->duration){
   a->x=a->end_x;a->ring=a->crossing_to;a->transit=WG_IDLE;
   a->ticks=0;a->impact_kind=0;return;
  }
  t=((int64_t)a->ticks*65536)/a->duration;
  t=(t*t*(196608-2*t))/(65536LL*65536LL);
  a->x=a->start_x+(int32_t)(((int64_t)(a->end_x-a->start_x)*t)/65536);
  return;
 }
 {
  int x,y;
  a->x+=a->vx;a->y+=a->vy;x=a->x>>16;y=a->y>>16;
  y=clamp(y,g->mat_top+14,g->mat_bottom-14);
  if(a->ring==WG_LEFT)x=clamp(x,g->outer_left+18,g->inner_left-13);
  else x=clamp(x,g->inner_right+13,g->outer_right-18);
  a->x=FIX(x);a->y=FIX(y);
 }
}
int wg_same_side(const wg_actor*a,const wg_actor*b){
 return a&&b&&a->ring==b->ring;
}
