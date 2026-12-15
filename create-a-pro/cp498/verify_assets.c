/* CP498 independent asset-layer pointer and sprite-index validator.
 * Usage: verify_assets source-data.win asset_layer_groups.csv
 * Reads but never modifies original binary. No inferred animation semantics.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t le32(const unsigned char *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static int get32(FILE *f, long off, uint32_t *result) {
    unsigned char bytes[4];
    if (off < 0 || fseek(f, off, SEEK_SET) != 0 || fread(bytes, 1, 4, f) != 4) return 0;
    *result = le32(bytes);return 1;
}
static int name_valid(FILE *f, uint32_t ptr, uint32_t str_start, uint32_t str_end) {
    char text[256]; size_t n = 0;
    if (ptr < str_start || ptr >= str_end || fseek(f, (long)ptr, SEEK_SET) != 0) return 0;
    int c;
    while ((c = fgetc(f)) > 0 && n+1 < sizeof(text)) text[n++] = (char)c;
    text[n] = '\0';return n > 0 && c == 0;
}
int main(int argc, char **argv) {
    if (argc != 3) {fprintf(stderr, "Usage: %s source-data.win asset_layer_groups.csv\n", argv[0]);return 2;}
    FILE *bin = fopen(argv[1], "rb"), *csv = fopen(argv[2], "r");
    if (!bin || !csv) {perror("open");return 2;}
    if (fseek(bin, 0, SEEK_END) != 0) return 2;
    long len = ftell(bin);uint32_t form = 0,declared = 0;
    if (!get32(bin, 0, &form) || form != UINT32_C(0x4d524f46) ||
        !get32(bin, 4, &declared) || (uint64_t)declared + 8 != (uint64_t)len) return 2;
    uint32_t str_lo = 0,str_hi = 0,spr_lo = 0,spr_hi = 0,spr_count = 0;
    for (long p = 8; p < len;) {
        uint32_t tag = 0, sz = 0;
        if (!get32(bin,p,&tag) || !get32(bin,p+4,&sz) || (uint64_t)p+8+sz > (uint64_t)len) return 2;
        if (tag == UINT32_C(0x47525453)) {str_lo=(uint32_t)(p+8);str_hi=str_lo+sz;}
        if (tag == UINT32_C(0x54525053)) {spr_lo=(uint32_t)(p+8);spr_hi=spr_lo+sz;}
        p += 8+(long)sz;
    }
    if (!str_lo || !spr_lo || !get32(bin,(long)spr_lo,&spr_count) ||
        (uint64_t)spr_lo+4+4*(uint64_t)spr_count > spr_hi) return 2;
    char line[4096];if (!fgets(line,sizeof(line),csv)) return 2;
    unsigned layers=0,assets=0;int error=0;
    while (fgets(line,sizeof(line),csv)) {
        char *room=strtok(line,",");char *layer=strtok(NULL,",");
        char *count_text=strtok(NULL,",");char *offset_text=strtok(NULL,",\r\n");
        if (!room || !layer || !count_text || !offset_text) {error=1;break;}
        (void)room;(void)layer;
        long off=strtol(offset_text,NULL,10);
        uint32_t expected=(uint32_t)strtoul(count_text,NULL,10),p0=0,p1=0,p2=0,reserved=0,n=0;
        if (off<0 || !get32(bin,off,&p0) || !get32(bin,off+4,&p1) ||
            !get32(bin,off+8,&p2) || !get32(bin,off+12,&reserved) ||
            !get32(bin,off+16,&n) || n!=expected || !n || n>1000 ||
            p0 != (uint32_t)(off+12) || p1 != (uint32_t)(off+16) ||
            p2 != (uint32_t)((uint64_t)off+20+4*(uint64_t)n+44*(uint64_t)n) || reserved!=0) {error=1;break;}
        uint32_t end_marker=1;
        if (!get32(bin,(long)p2,&end_marker) || end_marker!=0) {error=1;break;}
        for (uint32_t i=0;i<n;i++) {
            uint32_t placement=0,gfx=0,sprite=0,sprite_ptr=0,name_ptr=0;
            if (!get32(bin,off+20+4*(long)i,&placement) ||
                placement!=(uint32_t)((uint64_t)off+20+4*(uint64_t)n+44*(uint64_t)i) ||
                !get32(bin,(long)placement,&gfx) || !get32(bin,(long)placement+4,&sprite) ||
                sprite >= spr_count || !name_valid(bin,gfx,str_lo,str_hi) ||
                !get32(bin,(long)spr_lo+4+4*(long)sprite,&sprite_ptr) ||
                sprite_ptr < spr_lo || sprite_ptr >= spr_hi ||
                !get32(bin,(long)sprite_ptr,&name_ptr) ||
                !name_valid(bin,name_ptr,str_lo,str_hi)) {error=1;break;}
            assets++;
        }
        if (error) break;
        layers++;
    }
    fclose(bin);fclose(csv);
    if (error || layers!=14 || assets!=107) {
        fprintf(stderr,"CP498 ASSETS FAIL: layers=%u placements=%u\n",layers,assets);return 1;
    }
    printf("SWF_CP498_ASSETS_PASS layers=%u placements=%u indexed_sprites=%u\n", layers,assets,spr_count);
    return 0;
}
