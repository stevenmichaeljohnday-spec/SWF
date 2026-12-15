#include "swf_factory_audit.h"
#include <png.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Separate immutable source and opt-in native-palette candidate.
 * No fallback to stock wrestler names or the existing package dispatcher. */
#define SWF_FACTORY_LIMIT 512u
typedef struct {
    const char *name;
    const char *path;
    unsigned expect_w, expect_h;
} swf_art_contract;

static unsigned unique_count(const uint8_t *rgba, size_t n,
                             unsigned *alpha_covered, unsigned *mixed_alpha) {
    size_t capacity = 16;
    unsigned count = 0;
    uint32_t *seen;
    uint8_t *occupied;
    *alpha_covered = *mixed_alpha = 0;
    if (n > SIZE_MAX / 2u) return UINT32_MAX;
    while (capacity < n * 2u) capacity *= 2u;
    seen = calloc(capacity,sizeof *seen);
    occupied = calloc(capacity,sizeof *occupied);
    if (!seen || !occupied) {free(seen);free(occupied);return UINT32_MAX;}
    for (size_t i = 0; i < n; ++i) {
        const uint8_t *p = rgba + i * 4;
        uint32_t rgb = (uint32_t)p[0] << 16 | (uint32_t)p[1] << 8 | p[2];
        size_t j;
        if (p[3] != 0 && p[3] != 255) ++*mixed_alpha;
        if (p[3] == 0) continue;
        ++*alpha_covered;
        j = ((uint64_t)rgb * UINT64_C(11400714819323198485)) & (capacity-1);
        while (occupied[j] && seen[j] != rgb) j = (j + 1u) & (capacity-1);
        if (!occupied[j]) { occupied[j] = 1; seen[j] = rgb; ++count; }
    }
    free(seen);free(occupied);
    return count;
}
static int inspect(const char *folder, const swf_art_contract *contract) {
    char path[1024];
    png_image img;
    uint8_t *pixels = NULL;
    unsigned covered = 0, mixed = 0, colours = 0;
    int ok = 0;
    if (snprintf(path,sizeof(path),"%s/%s",folder,contract->path) >= (int)sizeof(path)) {
        fprintf(stderr,"FACTORY_REJECT %s path length\n",contract->name);return 1;
    }
    memset(&img,0,sizeof(img));img.version = PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_file(&img,path)) {
        fprintf(stderr,"FACTORY_REJECT %s PNG unreadable\n",contract->name);return 1;
    }
    if (img.width!=contract->expect_w || img.height!=contract->expect_h ||
        !img.width || !img.height || img.width>SWF_FACTORY_LIMIT || img.height>SWF_FACTORY_LIMIT) {
        fprintf(stderr,"FACTORY_REJECT %s dimensions %ux%u expected %ux%u\n",
            contract->name,img.width,img.height,contract->expect_w,contract->expect_h);
        png_image_free(&img);return 1;
    }
    img.format=PNG_FORMAT_RGBA;
    pixels=(uint8_t*)malloc(PNG_IMAGE_SIZE(img));
    if (!pixels) { png_image_free(&img);return 1; }
    if (!png_image_finish_read(&img,NULL,pixels,0,NULL)) {
        fprintf(stderr,"FACTORY_REJECT %s PNG decode\n",contract->name);
        free(pixels);png_image_free(&img);return 1;
    }
    colours=unique_count(pixels,(size_t)img.width*img.height,&covered,&mixed);
    /* No 1991 palette ceiling. Preserve full-colour / partial-alpha approved artwork. */
    ok = covered>0 && colours!=UINT32_MAX;
    printf("FACTORY_ASSET name=%s width=%u height=%u opaque=%u partial_alpha=%u visible_colours=%u palette_limit=NONE gate=%s\n",
        contract->name,img.width,img.height,covered,mixed,colours,ok?"PASS":"BLOCKED");
    free(pixels);png_image_free(&img);
    return ok?0:1;
}
int swf_factory_audit(const char *directory) {
    /* Original artwork is the production source of truth.
     * A 15-colour experiment is neither loaded nor mandatory. */
    static const swf_art_contract master[]={
        {"bulldog_approved","assets/bulldog.png",52u,94u},
        {"savage_approved","assets/savage.png",54u,99u},
    };
    int failures=0;
    if (!directory || !*directory) return 2;
    for (size_t i=0;i<sizeof(master)/sizeof(master[0]);++i)
        failures+=inspect(directory,&master[i]);
    printf("FACTORY_AUDIT source_integrity=%s palette_policy=UNRESTRICTED gameplay=NOT_VERIFIED\n",
           failures?"FAIL":"PASS");
    return failures?1:0;
}
