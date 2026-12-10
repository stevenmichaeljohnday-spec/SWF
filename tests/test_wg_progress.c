#include "wg_progress.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 wg_progress p={0};assert(wg_progress_update(&p,800,0)==0);
 assert(wg_progress_update(&p,800,1)==0);
 for(unsigned i=1;i<=2500;i++)assert(wg_progress_update(&p,800,1)==i);
 assert(wg_progress_update(&p,799,1)==0);
 assert(wg_progress_update(&p,799,1)==1);
 assert(wg_progress_update(&p,799,0)==0);
 assert(wg_progress_update(&p,799,1)==0);
 assert(wg_progress_update(NULL,800,1)==0);
 puts("CP362 passive progress monitor: stall windows and resets PASS");
}
