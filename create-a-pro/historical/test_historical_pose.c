#include "historical_pose.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>

int main(void) {
    swf_hist_pose p={0},prev={0}; swf_hist_anchor a={0};
    assert(swf_hist_count()==189);
    assert(swf_hist_lookup(0,&p,&a)==SWF_HIST_OK);
    assert(p.native_pose==0 && p.donor_sprite_id==0);
    assert(a.original_x_micro==54000000 && a.original_y_micro==230000000);
    assert(a.scaled_x_micro==22140000 && a.scaled_y_micro==94300000);
    assert(swf_hist_lookup(360,&p,&a)==SWF_HIST_OK);
    assert(p.donor_sprite_id==1023 && p.legacy_x==63);
    assert(a.original_x_micro==63407425 && a.original_y_micro==224000000);
    assert(a.scaled_x_micro==25997044 && a.scaled_y_micro==91840000);
    assert(swf_hist_to_px(a.scaled_x_micro)==26);
    assert(swf_hist_lookup(361,&p,&a)==SWF_HIST_OK);
    assert(p.donor_sprite_id==1025 && p.legacy_x==111);
    assert(a.original_x_micro==111407433);
    assert(a.scaled_x_micro==45677048);
    assert(swf_hist_lookup(535,&p,&a)==SWF_HIST_OK);
    assert(p.donor_sprite_id==599);
    assert(swf_hist_lookup(9999,&p,&a)==SWF_HIST_NOT_FOUND);
    assert(swf_hist_lookup(360,NULL,&a)==SWF_HIST_NULL);
    assert(swf_hist_lookup(360,&p,NULL)==SWF_HIST_NULL);
    assert(swf_hist_to_px(499999)==0 && swf_hist_to_px(500000)==1);
    assert(swf_hist_to_px(-499999)==0 && swf_hist_to_px(-500000)==-1);
    assert(swf_hist_to_px(INT64_MAX)==INT32_MAX);
    assert(swf_hist_to_px(INT64_MIN)==INT32_MIN);
    size_t seen=0, frac=0;
    for(unsigned pose=0;pose<600;pose++) {
        swf_hist_status s=swf_hist_lookup(pose,&p,&a);
        if(s==SWF_HIST_NOT_FOUND)continue;
        assert(s==SWF_HIST_OK && p.native_pose==pose);
        assert(!seen || prev.native_pose<p.native_pose);
        assert(p.donor_sprite_id<=1025);
        if(a.original_x_micro%1000000)frac++;
        assert(a.original_y_micro%1000000==0);
        assert(a.scaled_x_micro>0 && a.scaled_y_micro>0);
        prev=p;seen++;
    }
    assert(seen==189 && frac==2);
    cap0_match_actor actors[2];cap0_match_session session;
    cap0_match_ticket ticket, rebinding;
    assert(cap0_match_init(&session,actors,2)==CAP0_MATCH_OK);
    assert(cap0_match_bind(&session,0,1234567,8502,44,&ticket)==CAP0_MATCH_OK);
    assert(swf_hist_for_actor(&session,ticket,1234567,8502,360,&p,&a)==SWF_HIST_OK);
    assert(swf_hist_for_actor(&session,ticket,1234567,8503,360,&p,&a)==SWF_HIST_STALE);
    assert(swf_hist_for_actor(&session,ticket,1234568,8502,360,&p,&a)==SWF_HIST_STALE);
    assert(cap0_match_unbind(&session,ticket)==CAP0_MATCH_OK);
    assert(swf_hist_for_actor(&session,ticket,1234567,8502,360,&p,&a)==SWF_HIST_STALE);
    assert(cap0_match_bind(&session,0,1234567,8502,44,&rebinding)==CAP0_MATCH_OK);
    assert(rebinding.generation!=ticket.generation);
    assert(swf_hist_for_actor(&session,ticket,1234567,8502,360,&p,&a)==SWF_HIST_STALE);
    assert(swf_hist_for_actor(&session,rebinding,1234567,8502,361,&p,&a)==SWF_HIST_OK);
    printf("CP406 historical 189/189 source poses, exact fractional anchors, 41%% scaling, CAP0 identity/stale ticket PASS\n");
    return 0;
}
