#include "pose_dispatch.h"
#include <stdint.h>
#include <limits.h>
swf_dispatch_status swf_pose_dispatch_capture(
    const cap0_match_session *session, cap0_match_ticket ticket,
    uint64_t expected_performer, uint32_t expected_config,
    unsigned pose_word,int32_t sx,int32_t sy,unsigned sprite_list,
    int partner,swf_pose_draw_intent *out) {
    if (!out || !session) return SWF_DISPATCH_NULL;
    const cap0_match_actor *actor=cap0_match_get(session,ticket);
    if (!actor || actor->performer_id!=expected_performer ||
        actor->config_id!=expected_config || actor->package_id<12)
        return SWF_DISPATCH_STALE;
    if ((pose_word&0x7fffu)==0x7fffu) return SWF_DISPATCH_HIDDEN;
    if (sprite_list!=0 && sprite_list!=1 && sprite_list!=2 && sprite_list!=4)
        return SWF_DISPATCH_BAD_LIST;
    if (partner>=0) return SWF_DISPATCH_PAIRED_UNVERIFIED;
    swf_hist_pose hist;
    swf_hist_anchor anchors;
    if (swf_hist_for_actor(session,ticket,expected_performer,expected_config,
        pose_word&0x7fffu,&hist,&anchors)!=SWF_HIST_OK)
        return SWF_DISPATCH_UNMAPPED;
    const swf_pose_asset *asset=swf_pose_asset_by_id(hist.donor_sprite_id);
    if (!asset) return SWF_DISPATCH_UNMAPPED;
    swf_pose_draw_intent intent = {
        .actor_index=ticket.actor,.generation=ticket.generation,
        .performer_id=expected_performer,.config_id=expected_config,
        .native_pose=hist.native_pose,.donor_id=asset->donor_id,
        .flipped=(pose_word&0x8000u)!=0,.sprite_list=(uint8_t)sprite_list,
        .engine_sx=sx,.engine_sy=sy,
        .anchor_x_scaled_micro=anchors.scaled_x_micro,
        .anchor_y_scaled_micro=anchors.scaled_y_micro,
        .source_w=asset->width,.source_h=asset->height,
        .draw_w=(uint16_t)(((uint32_t)asset->width*41u+50u)/100u),
        .draw_h=(uint16_t)(((uint32_t)asset->height*41u+50u)/100u),
        .private_donor_filename=asset->filename
    };
    *out=intent;
    return SWF_DISPATCH_OK;
}
