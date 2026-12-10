#ifndef SWF_HUB_H
#define SWF_HUB_H
#include <stdint.h>
void swf_hub_register(void);
void swf_hub_video_draw(uint32_t *pixels,int pitch,int width,int height);
int swf_hub_pillar_selected(void);
#endif
