#include "swf_factory_audit.h"
#include <png.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Separate immutable source and opt-in native-palette candidate.
 * No fallback to stock wrestler names or the existing package dispatcher. */
#define SWF_FACTORY_LIMIT 512u
#define SWF_FACTORY_HASH 16384u

typedef struct {
    const char *name;
    const char *path;
    unsigned expect_w, expect_h;
    unsigned max_colours;
} swf_art_contract;

static unsigned unique_count(const uint8_t *rgba, size_t n,
                             unsigned *alpha_covered, unsigned *mixed_alpha) {
    uint32_t seen[SWF_FACTORY_HASH] = {0};
    uint8_t occupied[SWF_FACTORY_HASH] = {0};
    unsigned count = 0;
    *alpha_covered = *mixed_alpha = 0;
    for (size_t i = 0; i < n; ++i) {
        const uint8_t *p = rgba + i * 4;
        uint32_t rgb = (uint32_t)p[0] << 16 | (uint32_t)p[1] << 8 | p[2];
        uint32_t j;
        uint32_t probes = 0;
        if (p[3] != 0 && p[3] != 255) ++*mixed_alpha;
        if (p[3] < 128) continue;
        ++*alpha_covered;
        j = (rgb * UINT32_C(2654435761)) % SWF_FACTORY_HASH;
        while (occupied[j] && seen[j] != rgb) {
            if (++probes >= SWF_FACTORY_HASH) return UINT32_MAX;
            j = (j + 1u) % SWF_FACTORY_HASH;
        }
        if (!occupied[j]) { occupied[j] = 1; seen[j] = rgb; ++count; }
    }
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
    ok = covered>0 && mixed==0 && colours <= contract->max_colours;
    printf("FACTORY_ASSET name=%s width=%u height=%u opaque=%u partial_alpha=%u visible_colours=%u limit=%u gate=%s\n",
        contract->name,img.width,img.height,covered,mixed,colours,contract->max_colours,ok?"PASS":"BLOCKED");
    free(pixels);png_image_free(&img);
    return ok?0:1;
}
int swf_factory_audit(const char *directory) {
    /* Contract dimensions are from the user's approved dual-master WIP.
     * Savage source 90 colours is legal as a reference, but cannot yet be
     * represented as an authentic 15-colour native single-bank sprite. */
    static const swf_art_contract master[]={
        {"bulldog_source","assets/bulldog.png",52u,94u,UINT32_MAX},
        {"bulldog_palette_candidate","assets/bulldog_palette15_candidate.png",52u,94u,15u},
        {"savage_source","assets/savage.png",54u,99u,UINT32_MAX},
    };
    int failures=0;
    if (!directory || !*directory) return 2;
    for (size_t i=0;i<sizeof(master)/sizeof(master[0]);++i)
        failures+=inspect(directory,&master[i]);
    printf("FACTORY_AUDIT source_integrity=%s native_palette_candidate=%s gameplay=NOT_VERIFIED\n",
           failures?"FAIL":"PASS",failures?"BLOCKED":"PASS");
    return failures?1:0;
}
