#ifndef WF1989_REGISTRY_H
#define WF1989_REGISTRY_H
#include <stddef.h>
#include <stdint.h>
/* Independent config IDs; native game not yet linked to this opt-in registry. */
typedef struct {
 uint64_t performer_id;
 uint32_t era_config_id,private_pack_id;
 const char *name;
 uint16_t billed_inches,billed_lb; /* zero = not verified in current source */
 uint16_t approved_w,approved_h; /* zero = not approved */
 uint8_t source_pose_authenticated,treatment_d_approved;
 uint8_t source_sequences_complete,native_runtime_connected;
} wf1989_roster_entry;
typedef enum {WF1989_STAGE_MISSING=0,WF1989_STAGE_POSE_ONLY=1,
 WF1989_STAGE_ART_READY=2,WF1989_STAGE_NATIVE_GAMEPLAY=3} wf1989_stage;
extern const wf1989_roster_entry wf1989_roster[8];
const wf1989_roster_entry *wf1989_find_config(uint32_t id);
wf1989_stage wf1989_stage_for(const wf1989_roster_entry *e);
/* FAIL CLOSED: independent artistically approved assets + all native gameplay
 * require explicit certification. A donor package cannot imply playability. */
int wf1989_releasable(const wf1989_roster_entry *e);
#endif
