#include "title_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(int argc,char **argv) {
 if (argc!=2)return 2;
 swf_title_result r={0};
 assert(swf_title_lookup(argv[1],"wwf","1991-11-15",&r)==0);
 assert(r.status==SWF_TITLE_HOLDER && r.candidate_count==1 && !strcmp(r.holder[0],"Hulk Hogan"));
 assert(r.partial_coverage && strstr(r.source_url,"wwe.com")!=NULL);
 assert(swf_title_lookup(argv[1],"wwf","1991-11-27",&r)==0);
 assert(r.status==SWF_TITLE_TRANSITION && r.candidate_count==2);
 assert(swf_title_lookup(argv[1],"wwf","1991-12-15",&r)==0);
 assert(r.status==SWF_TITLE_UNKNOWN && r.candidate_count==0);
 r.candidate_count=777;
 assert(swf_title_lookup(argv[1],"wwf","1991-02-30",&r)==-1 && r.candidate_count==777);
 assert(swf_title_lookup(argv[1],"tag","1991-11-15",&r)==0 && r.status==SWF_TITLE_HOLDER);
 assert(!strcmp(r.holder[0],"The Legion of Doom"));
 assert(swf_title_lookup(argv[1],"anything' OR 1=1 --","1991-11-15",&r)==-1);
 puts("CP396 read-only SQLite championship boundary: PASS");return 0;
}
