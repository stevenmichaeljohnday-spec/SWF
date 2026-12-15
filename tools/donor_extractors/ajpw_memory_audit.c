/* AJPW donor reference memory capture audit; no ROM or gameplay integration. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int load(const char *path, uint8_t *buf, size_t n) {
    FILE *f = fopen(path, "rb");
    if (!f) { perror(path); return 0; }
    size_t got = fread(buf, 1, n, f);
    int extra = fgetc(f);
    int err = ferror(f);
    fclose(f);
    if (got != n || extra != EOF || err) {
        fprintf(stderr, "%s: expected exactly %zu bytes, got %zu%s\n",
                path, n, got, extra != EOF ? " or more" : "");
        return 0;
    }
    return 1;
}
static void audit(const uint8_t *oam, const uint8_t *vram, const uint8_t *cgram) {
    unsigned active = 0, offscreen = 0, opaque = 0;
    unsigned attribute_hist[256] = {0};
    unsigned pal_hist[8] = {0};
    for (unsigned i = 0; i < 128; i++) {
        unsigned x = oam[4*i], y = oam[4*i + 1];
        unsigned attr = oam[4*i + 3];
        unsigned high = (oam[512 + i/4] >> (2*(i%4))) & 3u;
        int sx = (int)x + ((high & 1u) ? 256 : 0);
        if (sx >= 256) sx -= 512;
        int sy = (int)y;
        if (sy >= 224) sy -= 256;
        int width = (high & 2u) ? 32 : 16;
        if (sx <= -width || sy <= -width || sx >= 256 || sy >= 224) {
            offscreen++;
            continue;
        }
        active++;
        attribute_hist[attr]++;
        pal_hist[(attr >> 1) & 7u]++;
    }
    for (unsigned i = 0; i < 256; i++) {
        unsigned color = (unsigned)cgram[2*i] | ((unsigned)cgram[2*i+1] << 8);
        if (color & 0x7fffu) opaque++;
    }
    unsigned nonzero_vram = 0;
    for (unsigned i = 0; i < 65536; i++) nonzero_vram += vram[i] != 0;
    printf("{\"capture\":\"SNES_OAM_VRAM_CGRAM\",\"oam_entries\":128,\"onscreen_entries\":%u,\"offscreen_entries\":%u,\"vram_nonzero_bytes\":%u,\"cgram_nonblack_colours\":%u,\"attributes\":[", active, offscreen, nonzero_vram, opaque);
    unsigned comma=0;
    for (unsigned i=0; i<256; i++) if (attribute_hist[i]) {
        printf("%s{\"attr\":%u,\"count\":%u}",comma++ ? ",":"",i,attribute_hist[i]);
    }
    printf("],\"palette_counts\":[");
    for (unsigned i=0; i<8; i++) printf("%s%u",i ? ",":"",pal_hist[i]);
    puts("]}");
}
int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "usage: ajpw_memory_audit OAM_544 VRAM_65536 CGRAM_512\n");
        return 2;
    }
    uint8_t *oam=malloc(544), *vram=malloc(65536), *cgram=malloc(512);
    if (!oam || !vram || !cgram) { fprintf(stderr,"out of memory\n"); free(oam);free(vram);free(cgram);return 2; }
    int ok=load(argv[1],oam,544) && load(argv[2],vram,65536) && load(argv[3],cgram,512);
    if (ok) audit(oam,vram,cgram);
    free(oam);free(vram);free(cgram);
    return ok ? 0 : 1;
}
