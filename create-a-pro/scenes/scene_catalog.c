#include "scene_catalog.h"
/* Schematic cues: NOT an original Superstars art/code port. */
#define C(t,k,v,x,y,p,n) {t,k,v,x,y,p,n}
static const swf_cue wm3[]={
 C(0,SWF_ACT_CUT,SWF_VIEW_AISLE,0,0,0,0),
 C(0,SWF_ACT_PROP_SET,SWF_VIEW_AISLE,1,0,SWF_PROP_CART,0),
 C(0,SWF_ACT_CART_MOVE,SWF_VIEW_AISLE,-120,104,SWF_PROP_CART,0),
 C(90,SWF_ACT_CART_MOVE,SWF_VIEW_AISLE,24,104,SWF_PROP_CART,0),
 C(150,SWF_ACT_CART_MOVE,SWF_VIEW_AISLE,168,104,SWF_PROP_CART,0),
 C(179,SWF_ACT_TRANSITION,SWF_VIEW_RING,0,0,0,0)
};
static const swf_cue wm6[]={
 C(0,SWF_ACT_CUT,SWF_VIEW_RAMP,0,0,0,0),
 C(0,SWF_ACT_CART_MOVE,SWF_VIEW_RAMP,-90,112,SWF_PROP_CART,0),
 C(105,SWF_ACT_CART_MOVE,SWF_VIEW_RAMP,70,112,SWF_PROP_CART,0),
 C(190,SWF_ACT_CART_MOVE,SWF_VIEW_RAMP,205,112,SWF_PROP_CART,0),
 C(239,SWF_ACT_TRANSITION,SWF_VIEW_RING,0,0,0,0)
};
static const swf_cue ramp[]={
 C(0,SWF_ACT_CUT,SWF_VIEW_RAMP,0,0,0,0),
 C(45,SWF_ACT_WRESTLER_MOVE,SWF_VIEW_RAMP,0,95,0,0),
 C(119,SWF_ACT_TRANSITION,SWF_VIEW_AISLE,0,0,0,0)
};
static const swf_cue backstage[]={
 C(0,SWF_ACT_CUT,SWF_VIEW_BACKSTAGE,0,0,0,0),
 C(30,SWF_ACT_CAMERA,SWF_VIEW_BACKSTAGE,128,0,0,0),
 C(119,SWF_ACT_TRANSITION,SWF_VIEW_RAMP,0,0,0,0)
};
static const swf_cue ambulance[]={
 C(0,SWF_ACT_CUT,SWF_VIEW_AMBULANCE,0,0,0,0),
 C(10,SWF_ACT_PROP_SET,SWF_VIEW_AMBULANCE,1,0,SWF_PROP_AMBULANCE,0),
 C(119,SWF_ACT_TRANSITION,SWF_VIEW_BACKSTAGE,0,0,0,0)
};
static const swf_cue buried[]={
 C(0,SWF_ACT_CUT,SWF_VIEW_GRAVESIDE,0,0,0,0),
 C(10,SWF_ACT_PROP_SET,SWF_VIEW_GRAVESIDE,1,0,SWF_PROP_GRAVE,0),
 C(119,SWF_ACT_TRANSITION,SWF_VIEW_BACKSTAGE,0,0,0,0)
};
static const swf_cue story[]={
 C(0,SWF_ACT_CUT,SWF_VIEW_STORYBOARD,0,0,0,0),
 C(1,SWF_ACT_PROP_SET,SWF_VIEW_STORYBOARD,1,0,SWF_PROP_DIBIASE,0),
 C(30,SWF_ACT_PROP_SET,SWF_VIEW_STORYBOARD,1,0,SWF_PROP_ANDRE,0),
 C(60,SWF_ACT_PROP_SET,SWF_VIEW_STORYBOARD,1,0,SWF_PROP_VIRGIL,0),
 C(90,SWF_ACT_CAPTION,SWF_VIEW_STORYBOARD,0,0,0,101),
 C(149,SWF_ACT_TRANSITION,SWF_VIEW_RING,0,0,0,0)
};
static const swf_sequence catalog[]={
 {SWF_ID_WM3_CART,"WM III ring cart - schematic",180,wm3,sizeof wm3/sizeof *wm3},
 {SWF_ID_WM6_CART,"WM VI ring cart - schematic",240,wm6,sizeof wm6/sizeof *wm6},
 {SWF_ID_ALT_RAMP,"alternate ramp - schematic",120,ramp,sizeof ramp/sizeof *ramp},
 {SWF_ID_BACKSTAGE,"backstage scrolling - schematic",120,backstage,sizeof backstage/sizeof *backstage},
 {SWF_ID_AMBULANCE,"ambulance environment - schematic",120,ambulance,sizeof ambulance/sizeof *ambulance},
 {SWF_ID_BURIED_ALIVE,"buried alive environment - schematic",120,buried,sizeof buried/sizeof *buried},
 {SWF_ID_MDM_ANDRE,"DiBiase Andre Universe scene - schematic",150,story,sizeof story/sizeof *story}
};
size_t swf_catalog_size(void){return sizeof catalog/sizeof *catalog;}
const swf_sequence *swf_catalog_get(uint32_t id){
 for(size_t i=0;i<swf_catalog_size();i++)if(catalog[i].scene_id==id)return &catalog[i];
 return 0;
}
