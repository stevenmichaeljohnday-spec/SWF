#include "frame_measure.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
/* Exact P5 native-sized donor masks from CP380 export tool. No fuzzy PGM
 * parser: binary header must be P5 / 320x240 / max 255. */
#define MASK_BYTES (320u*240u)
static int read_mask(const char *path, uint8_t *mask) {
    FILE *fp = fopen(path, "rb");
    if (!fp) {perror(path); return 0;}
    char header[15] = {0};
    const char expected[] = "P5\n320 240\n255\n";
    if (fread(header,1,sizeof expected-1,fp)!=sizeof expected-1 ||
        memcmp(header,expected,sizeof expected-1)!=0 ||
        fread(mask,1,MASK_BYTES,fp)!=MASK_BYTES || fgetc(fp)!=EOF) {
        fprintf(stderr,"bad PGM mask (expected exact P5 320x240): %s\n",path);
        fclose(fp);return 0;
    }
    if (ferror(fp)) {fclose(fp);return 0;}
    fclose(fp);return 1;
}
int main(int argc,char **argv) {
    if (argc!=5) {
        fprintf(stderr,"usage: %s attacker.pgm victim.pgm scanline tolerance_x\n",argv[0]);
        return 2;
    }
    char *end1=NULL,*end2=NULL;
    errno=0;long sl=strtol(argv[3],&end1,10),tol=strtol(argv[4],&end2,10);
    if (errno || !end1 || *end1 || !end2 || *end2 || sl<0 || sl>=240 || tol<0 || tol>320) {
        fprintf(stderr,"invalid scanline/tolerance\n");return 2;
    }
    uint8_t a[MASK_BYTES],b[MASK_BYTES];
    if (!read_mask(argv[1],a) || !read_mask(argv[2],b)) return 2;
    swf_frame_mask fa={a,sizeof a,320,240,320,0,true};
    swf_frame_mask fb={b,sizeof b,320,240,320,0,true};
    swf_frame_bounds ba={0},bb={0};
    if (swf_measure_frame(&fa,&ba)!=SWF_GEO_OK || swf_measure_frame(&fb,&bb)!=SWF_GEO_OK) {
        fprintf(stderr,"empty or invalid mask\n");return 2;
    }
    swf_contact_result result={0};
    swf_geo_status st=swf_contact_from_frame_masks(&fa,&fb,(uint16_t)sl,(int32_t)tol,0,&result);
    if (st!=SWF_GEO_OK) {
        fprintf(stderr,"no valid common-row contours (code %d)\n",st);return 2;
    }
    printf("attacker bbox=[%u,%u,%u,%u) pixels=%u\n",ba.x0,ba.y0,ba.x1,ba.y1,ba.occupied_pixels);
    printf("victim   bbox=[%u,%u,%u,%u) pixels=%u\n",bb.x0,bb.y0,bb.x1,bb.y1,bb.occupied_pixels);
    printf("scanline=%ld measured_contour_error_x=%d tolerance=%ld within=%s ready_for_visual_review=%s\n",
           sl,result.error_x_px,tol,result.within_tolerance?"yes":"no",
           result.ready_for_visual_review?"yes":"no");
    puts("Not a combat hitbox, action event, gameplay pass or visual certification.");
    return 0;
}
