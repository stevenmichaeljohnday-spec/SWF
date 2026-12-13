#ifndef SWF_CP406_HISTORICAL_POSE_H
#define SWF_CP406_HISTORICAL_POSE_H
#include <stddef.h>
#include <stdint.h>
#include "../runtime/cap0_match_ids.h"
/* Preview/staging only. CP380 original source offsets, not verified match hitboxes. */
typedef struct {
    uint16_t native_pose;
    uint16_t donor_sprite_id;
    int16_t legacy_x, legacy_y;
} swf_hist_pose;
typedef struct {
    int64_t original_x_micro, original_y_micro;
    int64_t scaled_x_micro, scaled_y_micro;
} swf_hist_anchor;
typedef enum {
    SWF_HIST_OK=0, SWF_HIST_NULL, SWF_HIST_NOT_FOUND, SWF_HIST_STALE
} swf_hist_status;
size_t swf_hist_count(void);
/* No sprite pixels or ROM data are committed. Exact two 6-decimal exceptions
   override the intentionally truncated CP405 integer table. */
swf_hist_status swf_hist_lookup(unsigned native_pose,
    swf_hist_pose *pose, swf_hist_anchor *anchor);
/* Resolve only an active, generation-valid CP390 match actor; caller explicitly
   supplies the expected independent performer/config identity. */
swf_hist_status swf_hist_for_actor(const cap0_match_session *session,
    cap0_match_ticket ticket, uint64_t performer_id, uint32_t config_id,
    unsigned native_pose, swf_hist_pose *pose, swf_hist_anchor *anchor);
/* Round only when a renderer explicitly needs pixel coordinates. */
int32_t swf_hist_to_px(int64_t micropixels);
#endif
