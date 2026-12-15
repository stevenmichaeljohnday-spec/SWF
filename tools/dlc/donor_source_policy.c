#include <stdint.h>
#include <assert.h>
#include <stdio.h>
typedef enum { WF91=1, SS89=2, WF12=3 } source;
/* No guessed Superstars scale. Fail closed until calibrated. */
static int project(source s,int32_t n,int32_t *out){
 if(!out)return 0;
 if(s==WF91){*out=n;return 1;}
 if(s!=WF12)return 0;
 int64_t v=(int64_t)n*41;
 *out=(int32_t)(v>=0?(v+50)/100:-((-v+50)/100));return 1;
}
int main(void){int32_t v=0;assert(project(WF91,100,&v)&&v==100);assert(project(WF12,100,&v)&&v==41);assert(project(WF12,-100,&v)&&v==-41);assert(!project(SS89,100,&v));assert(!project(0,100,&v));assert(!project(WF12,100,0));puts("PASS source-specific scale isolation");}
