#ifndef SWF_WG_FONT_H
#define SWF_WG_FONT_H
#include <stdint.h>
int wg_font_width(const char *text);
void wg_font_draw(uint32_t *pixels,int pitch,int width,int height,int center_x,int y,const char *text);
void wg_font_draw_fit(uint32_t *pixels,int pitch,int width,int height,int center_x,int y,int max_width,const char *text);
#endif
