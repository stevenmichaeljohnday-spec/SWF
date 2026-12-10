#ifndef SWF_HUB_NAV_H
#define SWF_HUB_NAV_H
/* CP361: semantic 2x2 Super WrestleFest front door, independent of artwork. */
typedef enum {
 SWF_PILLAR_WRESTLEFEST=0, SWF_PILLAR_UNIVERSE=1,
 SWF_PILLAR_EXHIBITION=2, SWF_PILLAR_TITAN_TOWERS=3,
 SWF_PILLAR_COUNT=4
} swf_pillar;
typedef struct {int selected; unsigned prior; } swf_hub_nav;
void swf_hub_nav_begin(swf_hub_nav *nav);
/* Returns selected pillar on a rising edge of B1/START, -1 otherwise. */
int swf_hub_nav_step(swf_hub_nav *nav,unsigned pad);
const char *swf_hub_pillar_name(int index);
#endif
