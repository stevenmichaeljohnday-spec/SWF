/* CP502 name-evidence audit. No runtime/move synchronisation assumptions. */
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAX_SPRITES=18893, EXPECTED_PAIRS=846, MAX_LINE=256 };

static int parse_unsigned(const char *text, unsigned *out) {
    if (text == NULL || *text == '\0' || *text == '-' || *text == '+') return 0;
    errno=0;
    char *end=NULL;
    const unsigned long v=strtoul(text,&end,10);
    if (errno != 0 || end == text || *end != '\0' || v>UINT_MAX) return 0;
    *out=(unsigned)v;
    return 1;
}
static int reject(const unsigned line, const char *why) {
    fprintf(stderr,"CP502 REJECT line %u: %s\n",line,why);
    return 2;
}
static int validate_catalogue(const char *filename) {
    FILE *fp=fopen(filename,"rb");
    if (fp == NULL) { perror(filename); return 2; }
    char line[MAX_LINE];
    unsigned count=0, equal=0, performer=0;
    unsigned char seen[MAX_SPRITES];
    memset(seen,0,sizeof(seen));
    while (fgets(line,sizeof(line),fp) != NULL) {
        const size_t len=strlen(line);
        if (len == 0 || line[len-1] != '\n') {
            fclose(fp);return reject(count+1,"truncated/oversize/missing newline");
        }
        line[len-1]='\0';
        char *values[7];unsigned vals[7];
        values[0]=line;
        for (int i=1;i<7;i++) {
            char *tab=strchr(values[i-1],'\t');
            if (!tab) { fclose(fp);return reject(count+1,"missing column"); }
            *tab='\0'; values[i]=tab+1;
        }
        if (strchr(values[6],'\t')) { fclose(fp);return reject(count+1,"extra column"); }
        for (int i=0;i<7;i++) {
            if (!parse_unsigned(values[i],&vals[i])) {
                fclose(fp);return reject(count+1,"invalid unsigned field");
            }
        }
        if (count >= EXPECTED_PAIRS || vals[0] != count) {
            fclose(fp);return reject(count+1,"nonconsecutive id or excessive candidates");
        }
        if (vals[1]>=MAX_SPRITES || vals[2]>=MAX_SPRITES || vals[1]==vals[2] ||
                vals[3]==0 || vals[4]==0 || vals[3]>10000 || vals[4]>10000 ||
                vals[5]>1 || vals[6]>1) {
            fclose(fp);return reject(count+1,"invalid source id, frame count or flag");
        }
        if ((vals[3]==vals[4]) != (vals[6]==1U)) {
            fclose(fp);return reject(count+1,"frame count flag disagrees with source counts");
        }
        if (seen[vals[1]]) {
            fclose(fp);return reject(count+1,"duplicate recipient candidate");
        }
        seen[vals[1]]=1;
        equal+=vals[6];performer+=vals[5];count++;
    }
    if (ferror(fp)) { fclose(fp);return reject(count+1,"read error"); }
    fclose(fp);
    if (count!=EXPECTED_PAIRS || equal!=229 || performer!=144)
        return reject(count,"unexpected catalogue totals; donor version changed");
    printf("SWF_CP502_NAME_ROLE_CANDIDATES_PASS records=%u equal=%u perform=%u\n",count,equal,performer);
    return 0;
}
int main(int argc,char **argv) {
    if (argc !=2) { fprintf(stderr,"usage: %s role_counterparts_native.tsv\n",argv[0]);return 2; }
    return validate_catalogue(argv[1]);
}
