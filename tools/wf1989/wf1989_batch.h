#ifndef SWF_WF1989_BATCH_H
#define SWF_WF1989_BATCH_H
#include <stddef.h>
#include <stdint.h>
/* Engine-neutral actor import checks: original WWF WrestleFest mechanics remain authoritative. */
enum {WF89_OK=0,WF89_BAD=-1,WF89_PENDING=-2};
enum {WF89_BODY_STANDARD=0,WF89_BODY_GIANT=1,WF89_BODY_SPECIAL=2};
enum {WF89_SPRITES=1u,WF89_ANIMATION=2u,WF89_PALETTE=4u,
      WF89_AVATAR=8u,WF89_HUD=16u,WF89_GEOMETRY=32u};
typedef struct {
    uint16_t source_actor_id,native_slot;
    uint8_t body_class;
    uint8_t evidence;
    uint16_t scale_percent;
    uint16_t source_width,source_height;
    uint16_t contact_x,contact_y;
    uint16_t body_width,body_height;
} wf89_actor;
typedef struct {unsigned width,height;unsigned body_width,body_height;} wf89_size;
int wf89_validate_batch(const wf89_actor *actors,size_t count);
int wf89_actor_size(const wf89_actor *actor,wf89_size *size);
/* Ready only after full artwork, animation, palette, portrait, HUD and geometry evidence. */
int wf89_native_ready(const wf89_actor *actor);
#endif
