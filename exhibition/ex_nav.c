/* CP360 data/behavior-only scene model. Only the original accessible
 * historical card and generic WarGames match are selectable at first.
 * Future What If variants are reserved but not visible/unlockable. */
#include "ex_nav.h"
void ex_nav_begin(ex_nav *s){
    if(!s)return;
    if(!s->return_pending){s->type=EX_TAG;s->variant=EX_CUSTOM;s->page=0;}
    s->return_pending=0;s->match_active=0;s->prior=s->prior_nav=0;
}
int ex_nav_visible_variants(int type){
    return type==EX_WARGAMES?2:type==EX_RUMBLE?1:0;
}
int ex_nav_capacity(int type){
    return type==EX_WARGAMES?4:type==EX_RUMBLE?1:0;
}
ex_action ex_nav_step(ex_nav *s,unsigned input){
    if(!s)return EX_NO_ACTION;
    unsigned press=(input&0x30u)&~s->prior;
    unsigned nav=(input&3u)&~s->prior_nav;
    s->prior=input&0x30u;s->prior_nav=input&3u;
    if(s->page==0){
        if(nav&1u)s->type=(s->type+1)%EX_TYPE_COUNT;
        if(nav&2u)s->type=(s->type+EX_TYPE_COUNT-1)%EX_TYPE_COUNT;
        if(press&0x20u)return EX_BACK_MODE;
        if(press&0x10u){
            s->variant=EX_CUSTOM;
            if(s->type==EX_TAG){s->match_active=1;return EX_LAUNCH_MATCH;}
            s->page=1;
        }
    }else{
        int visible=ex_nav_visible_variants(s->type);
        if(visible>1){
            if(nav&1u)s->variant=(s->variant+1)%visible;
            if(nav&2u)s->variant=(s->variant+visible-1)%visible;
        }
        if(press&0x20u)s->page=0;
        else if((press&0x10u)&&visible>0&&s->variant>=0&&s->variant<visible){
            s->match_active=1;
            return EX_LAUNCH_MATCH;
        }
    }
    return EX_NO_ACTION;
}
void ex_nav_return(ex_nav *s){
    if(!s||!s->match_active)return;
    s->match_active=0;s->return_pending=1;
    s->page=(s->type==EX_TAG)?0:1;
}
