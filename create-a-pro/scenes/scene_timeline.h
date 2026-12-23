/* CP383: isolated, asset-agnostic scene kernel. Not integrated into Arcade. */
#ifndef SWF_SCENE_TIMELINE_H
#define SWF_SCENE_TIMELINE_H
#include <stdint.h>
#include <stddef.h>
typedef enum {
 SWF_VIEW_RING=0, SWF_VIEW_AISLE, SWF_VIEW_RAMP, SWF_VIEW_BACKSTAGE,
 SWF_VIEW_GRAVESIDE, SWF_VIEW_AMBULANCE, SWF_VIEW_STORYBOARD
} swf_view;
typedef enum {
 SWF_ACT_CAMERA=0, SWF_ACT_CART_MOVE, SWF_ACT_WRESTLER_MOVE,
 SWF_ACT_PROP_SET, SWF_ACT_CUT, SWF_ACT_CAPTION, SWF_ACT_TRANSITION
} swf_action;
typedef enum {
 SWF_PROP_CART=1, SWF_PROP_CURTAIN, SWF_PROP_AMBULANCE, SWF_PROP_GRAVE,
 SWF_PROP_VIRGIL, SWF_PROP_ANDRE, SWF_PROP_DIBIASE
} swf_prop;
typedef struct {
 uint32_t frame;
 swf_action action;
 swf_view view;
 int16_t a,b;
 uint16_t prop;
 uint16_t cue_id;
} swf_cue;
typedef struct {
 uint32_t scene_id;
 const char *label;
 uint32_t duration_frames;
 const swf_cue *cues;
 size_t cue_count;
} swf_sequence;
typedef struct {
 const swf_sequence *sequence;
 size_t next_cue;
 uint32_t frame;
 swf_view view;
 int16_t cart_x,cart_y;
 uint8_t cart_visible;
 uint8_t finished;
} swf_player;
typedef void (*swf_emit_fn)(const swf_cue *cue,void *ctx);
enum { SWF_SCENE_OK=0, SWF_SCENE_INVALID=1, SWF_SCENE_OVERFLOW=2 };
int swf_scene_validate(const swf_sequence *seq);
int swf_scene_start(swf_player *player,const swf_sequence *seq);
int swf_scene_cart_at(const swf_sequence *seq,uint32_t frame,int16_t *x,int16_t *y);
int swf_scene_advance(swf_player *player,uint32_t frames,swf_emit_fn callback,void *ctx);
#endif
