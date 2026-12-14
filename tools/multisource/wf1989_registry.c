#include "wf1989_registry.h"
/* Eight candidates from authenticated CP442 1989 roster audit. Both restored
 * standing poses have private .pak previews, but NOT complete source anims.
 * Performer/config keys are not stock actor-table indices or move identities.
 * No other Superstars roster entries or art are invented. */
const wf1989_roster_entry wf1989_roster[8] = {
 {UINT64_C(0x1989000000000014),19890020u,20u,"Andre the Giant",88,520,56,118,1,1,0,0},
 {UINT64_C(0x1989000000000015),19890021u,21u,"Hulk Hogan",79,302,54,106,1,1,0,0},
 {UINT64_C(0x1989000000000016),19890022u,22u,"Randy Savage",0,0,0,0,0,0,0,0},
 {UINT64_C(0x1989000000000017),19890023u,23u,"Ultimate Warrior",0,0,0,0,0,0,0,0},
 {UINT64_C(0x1989000000000018),19890024u,24u,"Big Boss Man",0,0,0,0,0,0,0,0},
 {UINT64_C(0x1989000000000019),19890025u,25u,"Hacksaw Jim Duggan",0,0,0,0,0,0,0,0},
 {UINT64_C(0x198900000000001a),19890026u,26u,"Honky Tonk Man",0,0,0,0,0,0,0,0},
 {UINT64_C(0x198900000000001b),19890027u,27u,"Ted DiBiase",0,0,0,0,0,0,0,0}
};
const wf1989_roster_entry *wf1989_find_config(uint32_t id){
 for(size_t i=0;i<8;i++)if(wf1989_roster[i].era_config_id==id)return &wf1989_roster[i];
 return NULL;
}
wf1989_stage wf1989_stage_for(const wf1989_roster_entry *e){
 if(!e||!e->source_pose_authenticated||!e->treatment_d_approved)return WF1989_STAGE_MISSING;
 if(!e->source_sequences_complete)return WF1989_STAGE_POSE_ONLY;
 if(!e->native_runtime_connected)return WF1989_STAGE_ART_READY;
 return WF1989_STAGE_NATIVE_GAMEPLAY;
}
int wf1989_releasable(const wf1989_roster_entry *e){
 return wf1989_stage_for(e)==WF1989_STAGE_NATIVE_GAMEPLAY;
}
