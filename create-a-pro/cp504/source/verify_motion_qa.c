/* CP504 strict native verifier for ordinal-only source artwork motion QA.
   No temporal frame rate, role mapping, physics or gameplay certification. */
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COLUMNS 17
#define EXPECTED 846
static int parse_record(const char *source, long long values[COLUMNS]) {
    const char *p=source;
    for(int col=0;col<COLUMNS;++col){
        if(*p<'0'||*p>'9')return 0;
        errno=0;char *tail=NULL;long long value=strtoll(p,&tail,10);
        if(errno==ERANGE||tail==p)return 0;
        values[col]=value;
        if(col<COLUMNS-1){if(*tail!='\t')return 0;p=tail+1;}
        else p=tail;
    }
    if(*p=='\r')++p;
    if(*p=='\n')++p;
    return *p=='\0';
}
static int verify_record(const long long v[COLUMNS],int expected){
    if(v[0]!=(long long)expected||v[1]<0||v[2]<0||v[1]==v[2])return 0;
    if(v[3]<1||v[4]<1||v[3]>10000||v[4]>10000)return 0;
    if(v[5]<0||v[5]>v[3]||v[6]<0||v[6]>v[4])return 0;
    if(v[7]<0||v[7]>=v[3]||v[8]<0||v[8]>=v[4])return 0;
    if(v[9]<0||v[9]>v[3]||v[10]<0||v[10]>v[4])return 0;
    if(v[11]<0||v[11]>=v[3]||v[12]<0||v[12]>=v[4])return 0;
    if(v[13]!=1||v[14]!=0||v[15]!=0||v[16]!=0)return 0;
    return 1;
}
static int validate_file(const char *filename){
    FILE *fp=fopen(filename,"rb");if(!fp){perror(filename);return 2;}
    char line[512];long long v[COLUMNS];int rows=0;
    long long frames=0,blanks=0,holds=0,jumps=0,edges=0;
    while(fgets(line,sizeof(line),fp)){
        if(strchr(line,'\n')==NULL&&!feof(fp)){fprintf(stderr,"CP504 overlong native record\n");fclose(fp);return 1;}
        if(!parse_record(line,v)||!verify_record(v,rows)){
            fprintf(stderr,"CP504 invalid donor geometry row %d\n",rows);fclose(fp);return 1;
        }
        frames+=v[3]+v[4];blanks+=v[5]+v[6];holds+=v[7]+v[8];edges+=v[9]+v[10];jumps+=v[11]+v[12];
        ++rows;if(rows>EXPECTED){fclose(fp);return 1;}
    }
    if(ferror(fp)){fclose(fp);return 1;}fclose(fp);
    if(rows!=EXPECTED||frames!=11541||blanks!=116||holds!=149||edges!=419||jumps!=37){
        fprintf(stderr,"CP504 aggregate mismatch rows=%d frames=%lld blanks=%lld holds=%lld edges=%lld jumps=%lld\n",rows,frames,blanks,holds,edges,jumps);
        return 1;
    }
    printf("SWF_CP504_NATIVE_SOURCE_MOTION_QA_PASS candidates=%d frames=%lld holds=%lld blanks=%lld edges=%lld review_jumps=%lld\n",rows,frames,holds,blanks,edges,jumps);
    return 0;
}
int main(int argc,char **argv){
    if(argc!=2){fprintf(stderr,"Usage: verify_motion_qa motion_qa_native.tsv\n");return 2;}
    return validate_file(argv[1]);
}
