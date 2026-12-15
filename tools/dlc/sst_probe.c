/* CP398: read-only structural probe for WrestleFest Premium SST assets.
 * Validation of headers is not image decoding or gameplay certification.
 * clang -std=c11 -O2 -Wall -Wextra -Werror -o sst_probe sst_probe.c
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int inspect(const char *path) {
    uint8_t hdr[8];
    FILE *fp = fopen(path, "rb");
    if (!fp) { fprintf(stderr, "open failed: %s\n", path); return 1; }
    if (fseek(fp, 0, SEEK_END) != 0) { fclose(fp); return 1; }
    long length = ftell(fp);
    if (length < (long)sizeof(hdr) || fseek(fp, 0, SEEK_SET) != 0 ||
        fread(hdr, 1, sizeof(hdr), fp) != sizeof(hdr)) {
        fprintf(stderr, "truncated or unreadable: %s\n", path);
        fclose(fp); return 1;
    }
    fclose(fp);
    static const uint8_t signature[4] = {0, 't', 's', 's'};
    if (memcmp(hdr, signature, sizeof(signature)) != 0) {
        fprintf(stderr, "invalid SST signature: %s\n", path); return 1;
    }
    if (hdr[4] != 1 || hdr[5] != 0) {
        fprintf(stderr, "unexpected SST version bytes: %s\n", path); return 1;
    }
    printf("PASS,%ld,%02x%02x%02x%02x%02x%02x%02x%02x,%s\n", length,
      hdr[0],hdr[1],hdr[2],hdr[3],hdr[4],hdr[5],hdr[6],hdr[7],path);
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: sst_probe file.sst [...]\n"); return 2; }
    int failures = 0;
    for (int i = 1; i < argc; ++i) failures += inspect(argv[i]);
    return failures ? 1 : 0;
}
