#include "swfrm_pair_diagnostic.h"
#include <stdlib.h>
#include <string.h>
#define FRAME_BYTES ((size_t)SWFRM_STAGE_W * SWFRM_STAGE_H * 4u)
int swfrm_pair_diagnostic_frame(const swfrm_bank *bank,
    const swfrm_pair *candidate,
    uint16_t ordinal,
    const swfrm_stage_actor actors[2],
    const uint8_t *background_rgba,size_t background_bytes,
    uint8_t *out_rgba,size_t out_size,
    swfrm_pair_diagnostic *out_diag){
    uint16_t att=0,recv=0;
    if(!bank||!candidate||!actors||!out_rgba||!out_diag||out_size!=FRAME_BYTES||
       (background_rgba&&background_bytes!=FRAME_BYTES)||
       (!background_rgba&&background_bytes)||
       swfrm_pair_preview_at_ordinal(bank,candidate,ordinal,&att,&recv))return -1;
    if(att!=ordinal||recv!=ordinal||
       actors[0].actor_id!=candidate->attacker.actor_id||
       actors[1].actor_id!=candidate->receiver.actor_id||
       actors[0].sprite_id!=candidate->attacker.sprite_id||
       actors[1].sprite_id!=candidate->receiver.sprite_id||
       actors[0].frame_ordinal!=att||actors[1].frame_ordinal!=recv)return -2;
    swfrm_pair_diagnostic evidence={0};
    if(swfrm_measure_source_silhouettes(bank,actors,&evidence.silhouette))return -3;
    /* Rendering in temporary memory makes publication atomic, even if the
       decoder rejects a late malformed source PNG. */
    uint8_t *scratch=malloc(FRAME_BYTES);
    if(!scratch)return -4;
    int status=swfrm_stage_render_diagnostic(bank,actors,2,background_rgba,
        background_bytes,scratch,FRAME_BYTES,evidence.stage);
    if(!status&&(evidence.stage[0].cropped_by_viewport||
                  evidence.stage[1].cropped_by_viewport))status=-5;
    if(!status){
       evidence.ordinal=ordinal;
       evidence.source_ordinal_verified=1;
       evidence.gameplay_authorized=0;
       evidence.spatial_overlap_is_hit=0;
       memcpy(out_rgba,scratch,FRAME_BYTES);
       *out_diag=evidence;
    }
    free(scratch);
    return status;
}
