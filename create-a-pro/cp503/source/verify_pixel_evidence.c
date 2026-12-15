/* CP503 independent native verifier for donor-original RGBA frame audit summaries.
   Deliberately does not infer animation duration, attacker/recipient roles or gameplay. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>

static int parse_line(const char *s, long long *v) {
    const char *cursor=s;
    for(int col=0;col<15;++col){
        if(*cursor<'0'||*cursor>'9')return 0;
        errno=0;char *end=NULL;
        long long value=strtoll(cursor,&end,10);
        if(errno==ERANGE||end==cursor)return 0;
        v[col]=value;
        if(col<14){if(*end!='\t')return 0;cursor=end+1;}
        else cursor=end;
    }
    if(*cursor=='\r')++cursor;
    if(*cursor=='\n')++cursor;
    return *cursor=='\0';
}
static int verify_line(const long long *v, int expected) {
    if(v[0]!=expected||v[1]<0||v[2]<0||v[1]==v[2]||v[3]<1||v[4]<1)return 0;
    if(v[5]<0||v[5]>v[3]||v[6]<0||v[6]>v[4])return 0;
    if(v[7]<0||v[7]>=v[3]||v[8]<0||v[8]>=v[4])return 0;
    if(v[9]<0||v[9]>v[12]||v[10]<0||v[10]>v[12])return 0;
    if(v[11]<1||v[11]>v[12]||v[12]!=v[3]+v[4])return 0;
    if(v[13]!=0||v[14]!=0)return 0;
    if(v[5]+v[6]+v[10]!=v[12])return 0; /* pixel audit: every frame visible or blank */
    return 1;
}
static int validate_file(const char *path) {
    FILE *fp=fopen(path,"rb");if(!fp){perror(path);return 2;}
    char line[512];long long v[15];int rows=0;
    long long frames=0,blank=0,placeholder=0,repeats=0;
    while(fgets(line,sizeof(line),fp)){
        if(!strchr(line,'\n')&&!feof(fp)){fprintf(stderr,"overlong row\n");fclose(fp);return 1;}
        if(!parse_line(line,v)||!verify_line(v,rows)){
            fprintf(stderr,"CP503 invalid donor audit row %d\n",rows);fclose(fp);return 1;
        }
        frames+=v[12];blank+=v[10];placeholder+=v[9];repeats+=v[7]+v[8];++rows;
        if(rows>846){fclose(fp);return 1;}
    }
    if(ferror(fp)){fclose(fp);return 1;}fclose(fp);
    if(rows!=846||frames!=11541||blank!=116||placeholder!=116||repeats!=149){
        fprintf(stderr,"CP503 aggregate mismatch: rows=%d frames=%lld blank=%lld placeholder=%lld repeats=%lld\n",rows,frames,blank,placeholder,repeats);
        return 1;
    }
    printf("SWF_CP503_NATIVE_PIXEL_AUDIT_PASS candidates=%d frames=%lld blank=%lld held=%lld original_pages=50\n",rows,frames,blank,repeats);
    return 0;
}
int main(int argc,char **argv){
    if(argc!=2){fprintf(stderr,"Usage: %s pixel_validation_native.tsv\n",argv[0]);return 2;}
    return validate_file(argv[1]);
}
