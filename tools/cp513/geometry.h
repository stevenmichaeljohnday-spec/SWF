#ifndef SWF_GEOMETRY_H
#define SWF_GEOMETRY_H
/* Arcade calibration, not a physical-world conversion. Reference values
 * preserve the native boxes. No mass-based damage. */
static inline int swf_geometry_valid(unsigned reach,unsigned radius,unsigned height_mm)
{
    return reach>=1 && reach<=64 && radius>=1 && radius<=32 &&
           height_mm>=1000 && height_mm<=2500;
}
static inline int swf_scale_offset(int offset,unsigned value,unsigned reference)
{
    int magnitude=(offset<0 ? -offset : offset)*(int)value;
    int scaled=(magnitude+(int)reference/2)/(int)reference;
    return offset<0 ? -scaled : scaled;
}
#endif
