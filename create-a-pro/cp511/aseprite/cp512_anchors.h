#pragma once
#include <stdint.h>
typedef struct {int x,y,z;} anchor;
int swf_anchor(int kind,unsigned index,anchor *out);
void swf_project(int32_t x,int32_t y,int32_t z,int cx,int cy,int hx,int hy,int16_t *sx,int16_t *sy);
int swf_corner_anchor(unsigned corner,int perch,int offset,anchor *out);
