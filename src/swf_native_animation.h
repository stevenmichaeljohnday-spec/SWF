#ifndef SWF_NATIVE_ANIMATION_H
#define SWF_NATIVE_ANIMATION_H
/* Data-driven Sprite Factory animation routes. Shared C motion/physics
 * and collision are independent of each wrestler's authored art poses.
 * 1=own pose resolved, 0=no override, -1=invalid. */
int swf_native_animation_pose(unsigned wrestler,unsigned move,int impact,unsigned *pose);
#endif
