#ifndef SWF_CP473_NATIVE_PAIR_TIMELINE_H
#define SWF_CP473_NATIVE_PAIR_TIMELINE_H
#include <stdint.h>
#include <stddef.h>
/* A diagnostic on ACTUAL observed stock native engine telemetry.
 * The native hotspot is neither a sprite foot nor an impact position.
 * No gameplay state is read or written by this CSV analyzer. */
enum { SWF473_OK=0, SWF473_BAD=-1, SWF473_MALFORMED=-2,
       SWF473_INCOMPLETE=-3, SWF473_RANGE=-4 };
typedef struct {
 uint64_t frames_observed, first_frame, last_frame;
 uint64_t mutual_pair_frames, unpaired_frames, pairing_episodes;
 uint64_t first_mutual_frame, last_mutual_frame, mutual_hotspot_coincidences;
 uint64_t paired_pose_unchanged_frames, paired_hotspots_unchanged_frames;
 uint64_t slot_a_animation_changes, slot_b_animation_changes;
 uint64_t slot_a_frame_advances, slot_b_frame_advances;
 uint64_t max_consecutive_mutual_frames, max_consecutive_pose_unchanged;
 uint32_t slot_a,slot_b;
 uint8_t native_stock_observation,foot_position_measured;
 uint8_t authentic_2012_source_crosswalk,impact_timing_certified;
 uint8_t gameplay_certified;
} swf473_native_timeline_report;
/* Parses the exact CP472 CSV schema; requires every frame to have one
 * record for both slots and strictly increasing consecutive frame IDs.
 * All output is atomic on error. 100k frame upper bound. */
int swf473_analyse_native_csv(const char *path,uint32_t slot_a,uint32_t slot_b,
                              swf473_native_timeline_report *out);
#endif
