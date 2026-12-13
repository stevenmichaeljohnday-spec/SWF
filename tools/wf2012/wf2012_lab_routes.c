#include "wf2012_lab_routes.h"
#include "wf2012_native_bridge.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define ROUTE_CAP (38u*63u)
static int initialized, result;
static int parse_fields(char *line,long values[6]) {
    char *p=line;
    for(int i=0;i<6;i++) {
        char *end;
        while(isspace((unsigned char)*p))p++;
        if(!*p || *p=='#')return -1;
        errno=0; values[i]=strtol(p,&end,10);
        if(errno || end==p || values[i]<0 || values[i]>65535)return -1;
        p=end;
        while(*p==' ' || *p=='\t')p++;
        if(i<5){if(*p!=',')return -1;p++;}
    }
    while(*p==' '||*p=='\t'||*p=='\r'||*p=='\n')p++;
    return (*p=='\0'||*p=='#')?0:-1;
}
int wf2012_lab_init(void){
    if(initialized)return result;
    initialized=1;
    const char *mode=getenv("WF2012_LAB_ENABLE");
    const char *name=getenv("WF2012_ROUTE_FILE");
    if(!mode || strcmp(mode,"1") || !name || !*name)return result=0;
    FILE *f=fopen(name,"r");
    if(!f){fprintf(stderr,"WF2012_LAB_REJECT file unavailable\n");return result=-1;}
    wf2012_crosswalk *rows=calloc(ROUTE_CAP,sizeof *rows);
    if(!rows){fclose(f);return result=-2;}
    size_t count=0;char line[256];int lineno=0,bad=0;
    while(fgets(line,sizeof line,f)){
        lineno++;
        if(!strchr(line,'\n') && !feof(f)){bad=1;break;}
        char *p=line;while(isspace((unsigned char)*p))p++;
        if(!*p || *p=='#')continue;
        long v[6];
        if(parse_fields(p,v) || count>=ROUTE_CAP ||
            v[0]>255||v[1]>255||v[2]>255||v[3]>255||v[4]>32767||v[5]>255){bad=1;break;}
        rows[count++]=(wf2012_crosswalk){(unsigned char)v[0],(unsigned char)v[1],
            (unsigned char)v[2],(unsigned char)v[3],(short)v[4],(unsigned char)v[5]};
    }
    if(ferror(f))bad=1;
    fclose(f);
    if(!bad && count)bad=wf2012_bind_routes(rows,count)!=0;
    if(!bad && !count)bad=1;
    if(bad){fprintf(stderr,"WF2012_LAB_REJECT line=%d count=%zu; no route changes\n",lineno,count);result=-3;}
    else {fprintf(stderr,"WF2012_LAB_ACTIVE validated_routes=%zu; EXPERIMENTAL NOT CERTIFIED\n",count);result=(int)count;}
    free(rows);
    return result;
}
