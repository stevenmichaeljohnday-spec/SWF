#ifndef SWF_EX_NAV_H
#define SWF_EX_NAV_H
/* Independent Exhibition navigation contract; no graphics or engine globals. */
typedef enum {EX_TAG=0, EX_RUMBLE=1, EX_WARGAMES=2, EX_TYPE_COUNT=3} ex_type;
typedef enum {EX_CUSTOM=0, EX_WRESTLEWAR_91=1, EX_WHATIF_88=2, EX_INVASION=3} ex_variant;
typedef struct {
    int type,variant,page,match_active,return_pending;
    unsigned prior,prior_nav;
} ex_nav;
typedef enum {EX_NO_ACTION=0, EX_LAUNCH_MATCH=1, EX_BACK_MODE=2} ex_action;
void ex_nav_begin(ex_nav *s);
ex_action ex_nav_step(ex_nav *s,unsigned input);
void ex_nav_return(ex_nav *s);
int ex_nav_visible_variants(int type);
int ex_nav_capacity(int type);
#endif
