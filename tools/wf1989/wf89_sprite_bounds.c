#include "wf89_sprite_bounds.h"
#include <limits.h>
int wf89_visible_bounds(const uint8_t *rgba, unsigned width, unsigned height,
                        wf89_rect reviewed, wf89_rect *visible) {
    if(!rgba||!visible||!width||!height||width>4096u||height>4096u||
       reviewed.x0>=reviewed.x1||reviewed.y0>=reviewed.y1||
       reviewed.x1>width||reviewed.y1>height)return -1;
    unsigned x0=UINT_MAX,y0=UINT_MAX,x1=0,y1=0;
    for(unsigned y=reviewed.y0;y<reviewed.y1;y++)
      for(unsigned x=reviewed.x0;x<reviewed.x1;x++)
        if(rgba[((size_t)y*width+x)*4u+3u]){
          if(x0>x)x0=x;if(y0>y)y0=y;
          if(x1<x+1u)x1=x+1u;if(y1<y+1u)y1=y+1u;
        }
    if(x0==UINT_MAX)return -2;
    *visible=(wf89_rect){x0,y0,x1,y1};
    return 0;
}
