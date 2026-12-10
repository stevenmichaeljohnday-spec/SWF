/* CP354: opt-in crowded-arena spatial awareness, no golden-master changes. */
#include "wg_spatial.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
static int32_t clamp32(int32_t x,int32_t lo,int32_t hi){return x<lo?lo:x>hi?hi:x;}
static int absi(int a){return a<0?-a:a;}
static int sign(int x,int fallback){return x?x>0?1:-1:fallback;}
int wg_space_group_depth(int own,int mate,int linked){
    return linked?(int)(((int64_t)own+mate)/2):own;
}
/* CP355: a new authentic grapple composes at the midpoint of both men.
 * Do not form it underneath a third active character/locked animation.
 * This rejects only new paired grabs; never teleports locked wrestlers. */
int wg_space_pair_clear(const wg_space_body *b,int n,int first,int second){
    if(!b||n<2||n>WG_SPACE_CAP||first<0||second<0||first>=n||second>=n||first==second)
        return 0;
    const wg_space_body *a=&b[first],*v=&b[second];
    if(!a->mode||!v->mode||a->ring>1||v->ring!=a->ring||
       a->partner>=0||v->partner>=0)return 0;
    int32_t mx=(int32_t)(((int64_t)a->x+v->x)/2);
    int32_t my=(int32_t)(((int64_t)a->y+v->y)/2);
    for(int j=0;j<n;j++){
        if(j==first||j==second||!b[j].mode||b[j].ring!=a->ring)continue;
        int dx=absi((int)((b[j].x-mx)/65536));
        int dy=absi((int)((b[j].y-my)/65536));
        if(b[j].mode==2){
            int linked=b[j].partner>=0&&b[j].partner<n&&
                       b[b[j].partner].partner==j;
            if(dx<(linked?45:30)&&dy<(linked?26:19))return 0;
        }else if(dx<15&&dy<10)return 0;
    }
    return 1;
}
unsigned wg_space_overlap(const wg_space_body *b,int n){
    if(!b||n<1||n>WG_SPACE_CAP)return 0;
    unsigned total=0;
    for(int i=0;i<n;i++)if(b[i].mode&&b[i].ring<=1)
      for(int j=i+1;j<n;j++)if(b[j].mode&&b[i].ring==b[j].ring
          &&b[i].partner!=j&&b[j].partner!=i){
        int dx=absi((int)((b[i].x-b[j].x)/65536));
        int dy=absi((int)((b[i].y-b[j].y)/65536));
        if(dx<26&&dy<15)total+=(unsigned)((26-dx)*(15-dy));
      }
    return total;
}
/* Two passes, small capped corrections, stable by object slot. Two of the
 * original WrestleFest sprites may intentionally overlap as a single paired
 * move. Their body coordinates are protected, but free third parties must
 * move out of the paired animation's space. We never shift a locked actor. */
wg_space_stats wg_space_resolve(wg_space_body *b,int n,int32_t left[2],
    int32_t right[2],int32_t top,int32_t bottom){
    wg_space_stats out={0};
    if(!b||!left||!right||n<1||n>WG_SPACE_CAP)return out;
    wg_space_body original[WG_SPACE_CAP];
    memcpy(original,b,(size_t)n*sizeof *b);
    unsigned initial=wg_space_overlap(b,n);
    for(int pass=0;pass<2;pass++) for(int i=0;i<n;i++){
        if(!b[i].mode||b[i].ring>1)continue;
        for(int j=i+1;j<n;j++){
            if(!b[j].mode||b[j].ring!=b[i].ring)continue;
            if(b[i].partner==j||b[j].partner==i)continue;
            int dx=(int)((b[j].x-b[i].x)>>16);
            int dy=(int)((b[j].y-b[i].y)>>16);
            if(absi(dx)>=26||absi(dy)>=15)continue;
            out.tested++;out.contacts++;
            int im=b[i].mode==1, jm=b[j].mode==1;
            if(!im&&!jm){out.locked_conflicts++;continue;}
            int free_slot=im?i:j;
            int other=free_slot==i?j:i;
            /* Resolve the shortest geometric penetration, but if blocked
             * by the ring's fence use the orthogonal axis. Maximum 3 px
             * per pass, 6 px per frame, to preserve original motion feel. */
            int xsep=(int)((b[free_slot].x-b[other].x)>>16);
            int ysep=(int)((b[free_slot].y-b[other].y)>>16);
            int nx=26-absi(xsep),ny=15-absi(ysep);
            int p=(int)b[free_slot].ring;
            int32_t lo=left[p],hi=right[p];
            int32_t cx=b[free_slot].x,cy=b[free_slot].y;
            int pref_y=ny<=nx;
            for(int axis=0;axis<2;axis++){
                int use_y=axis==0?pref_y:!pref_y;
                int needed=use_y?ny:nx;
                int amount=needed<3?needed:3;
                if(!amount)continue;
                int s=use_y?sign(ysep,((free_slot+other)&1)?1:-1):
                                sign(xsep,free_slot<other?-1:1);
                int32_t candidate=use_y?clamp32(cy+(s*amount*65536),top,bottom):
                                             clamp32(cx+(s*amount*65536),lo,hi);
                if(candidate!=(use_y?cy:cx)){
                    if(use_y)cy=candidate;else cx=candidate;
                    break;
                }
            }
            if(cx!=b[free_slot].x||cy!=b[free_slot].y){
                b[free_slot].x=cx;b[free_slot].y=cy;out.moved++;
            }
            /* The non-anchored pair gets a second opportunity to move apart
             * without ever shifting a true paired animation. */
            if(im&&jm){
                int k=other;
                int revx=(int)((b[k].x-b[free_slot].x)>>16);
                int revy=(int)((b[k].y-b[free_slot].y)>>16);
                int32_t old=b[k].y;
                int32_t want=clamp32(old+(sign(revy,k<free_slot?-1:1)*65536),top,bottom);
                if(want!=old){b[k].y=want;out.moved++;}
                else{
                    old=b[k].x;
                    want=clamp32(old+(sign(revx,k<free_slot?-1:1)*65536),lo,hi);
                    if(want!=old){b[k].x=want;out.moved++;}
                }
            }
        }
    }
    /* A local separation correction can sometimes crowd a third person.
     * Do not accept a step that worsens total physical penetration. We
     * prefer an unchanged frame to accidentally making Golden-Master
     * crowding worse. Paired animation links are always protected. */
    if(wg_space_overlap(b,n)>initial){
        memcpy(b,original,(size_t)n*sizeof *b);
        out.moved=0;
    }
    return out;
}
int wg_space_pick_target(const wg_space_body *b,const uint8_t *team,
    int n,int self,const uint8_t *selected,const uint8_t *occupied){
    if(!b||!team||!selected||!occupied||n<1||n>WG_SPACE_CAP||self<0||self>=n||!b[self].mode)return -1;
    int best=-1;int64_t best_score=0;
    for(int j=0;j<n;j++){
        if(j==self||!b[j].mode||team[j]==team[self]||b[j].ring!=b[self].ring)continue;
        int64_t dx=((int64_t)b[j].x-b[self].x)/65536;
        int64_t dy=((int64_t)b[j].y-b[self].y)/65536;
        int64_t score=dx*dx+dy*dy;
        /* congestion cost is intentionally capped against across-ring chase;
           retain pressure on a close foe when the alternatives are distant */
        score+=(int64_t)selected[j]*2800;
        if(occupied[j])score+=3400;
        /* CP355: prefer a clear prospective grapple space while retaining
         * an opponent if every nearby position is already congested. */
        if(b[self].mode==1&&b[j].mode==1 &&
           !wg_space_pair_clear(b,n,self,j))score+=9000;
        if(best<0||score<best_score){best=j;best_score=score;}
    }
    return best;
}
