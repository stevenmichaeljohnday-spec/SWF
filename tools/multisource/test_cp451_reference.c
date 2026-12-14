#include "wf1989_treatment_d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int read(const char *p,unsigned char *buf,size_t n){FILE *f=fopen(p,"rb");if(!f)return -1;size_t got=fread(buf,1,n,f);int more=fgetc(f);fclose(f);return got==n&&more==EOF?0:-1;}
int main(int argc,char **argv){
 if(argc!=5){fprintf(stderr,"usage: test_cp451_reference ACTOR A.rgba D.rgba native-output.rgba\n");return 2;}
 const wf1989_recipe *r=wf1989_treatment_d_recipe(argv[1]);
 if(!r)return 2;
 size_t n=(size_t)r->width*r->height*4;
 unsigned char *a=malloc(n),*d=malloc(n),*out=malloc(n);
 if(!a||!d||!out||read(argv[2],a,n)||read(argv[3],d,n))return 3;
 wf1989_conversion_audit audit={0};
 int rc=wf1989_convert(r,a,r->width,r->height,WF1989_REFERENCE_EXACT,out,n,&audit);
 if(rc||memcmp(out,d,n)){fprintf(stderr,"mismatch %s, rc=%d\n",argv[1],rc);return 4;}
 printf("%s EXACT: %u palette pixels, %u base exception pixels, %u D refinements, %016llx FNV PASS\n",argv[1],audit.palette_pixels,audit.source_pose_exceptions,audit.refined_pixels,(unsigned long long)wf1989_hash_rgba(out,n));
 FILE *f=fopen(argv[4],"wb");if(!f||fwrite(out,1,n,f)!=n||fclose(f))return 5;
 /* canonical pose must be exact reference for surgical refinements */
 a[7]^=1;
 if(wf1989_convert(r,a,r->width,r->height,WF1989_REFERENCE_EXACT,out,n,&audit)!=WF1989_BAD_REFERENCE)return 6;
 free(a);free(d);free(out);return 0;
}
