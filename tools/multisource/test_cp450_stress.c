#include "cp450_contact_lab.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static uint32_t rng=0xC0450u;
static uint32_t r(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint32_t absdiff(int32_t a,int32_t b){return a>=b?(uint32_t)(a-b):(uint32_t)(b-a);}
int main(void){
 for(unsigned trial=0;trial<1024;trial++){
  uint8_t ab[4*9*9]={0},vb[4*9*9]={0};
  swf_contact_image a={ab,9,9,9*4,(int32_t)(r()%39)-19,(int32_t)(r()%39)-19,1};
  swf_contact_image v={vb,9,9,9*4,(int32_t)(r()%39)-19,(int32_t)(r()%39)-19,1};
  unsigned na=0,nv=0;
  for(unsigned i=0;i<81;i++){
   if((r()%10)<3){ab[i*4+3]=255;na++;}
   if((r()%10)<3){vb[i*4+3]=255;nv++;}
  }
  if(!na){ab[3]=255;na=1;}
  if(!nv){vb[3]=255;nv=1;}
  uint32_t best=UINT32_MAX,overlap=0;
  for(unsigned j=0;j<81;j++)if(ab[j*4+3])for(unsigned k=0;k<81;k++)if(vb[k*4+3]){
    int32_t ax=a.left+(int32_t)(j%9),ay=a.top+(int32_t)(j/9);
    int32_t bx=v.left+(int32_t)(k%9),by=v.top+(int32_t)(k/9);
    uint32_t d=absdiff(ax,bx)+absdiff(ay,by);
    if(d<best)best=d;
    if(d==0)overlap++;
  }
  swf_contact_measurement m={0};
  assert(swf_contact_measure(&a,&v,&m)==SWF_CONTACT_OK);
  assert(m.nearest_manhattan_px==best&&m.overlap_opaque==overlap);
  assert(m.attacker_opaque==na&&m.victim_opaque==nv);
 }
 puts("CP450 PASS: 1024 seeded randomized silhouette scenarios crosschecked against exhaustive ground truth");
}
