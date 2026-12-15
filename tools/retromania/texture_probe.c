/* Read-only audit of GameMaker BZ2+YYG-QOI .yytex files.
 * No donor graphics are embedded in source control.
 * clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic texture_probe.c -lbz2 -o texture_probe
 */
#include <bzlib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define YY_MAX_FILE (64u * 1024u * 1024u)
#define YY_MAX_UNPACKED (128u * 1024u * 1024u)

static uint16_t u16le(const unsigned char *p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}
static uint32_t u32le(const unsigned char *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static int probe(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { perror(path); return 1; }
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return 1; }
    long flen = ftell(f);
    if (flen < 16 || (unsigned long)flen > YY_MAX_FILE) {
        fprintf(stderr, "%s: invalid input length\n", path); fclose(f); return 1;
    }
    if (fseek(f, 0, SEEK_SET) != 0) { fclose(f); return 1; }
    unsigned char *input = malloc((size_t)flen);
    if (!input) { fclose(f); return 1; }
    int fail = 0;
    if (fread(input, 1, (size_t)flen, f) != (size_t)flen) fail = 1;
    fclose(f);
    if (fail || memcmp(input, "2zoq", 4) != 0 ||
        memcmp(input + 12, "BZh", 3) != 0) {
        fprintf(stderr, "%s: not BZ2+YYG-QOI\n", path);
        free(input); return 1;
    }
    uint16_t outer_w = u16le(input + 4), outer_h = u16le(input + 6);
    uint32_t outer_len = u32le(input + 8);
    if (outer_w == 0 || outer_h == 0 || outer_len < 12 ||
        outer_len > YY_MAX_UNPACKED) {
        fprintf(stderr, "%s: out-of-range outer header\n", path);
        free(input); return 1;
    }
    unsigned char *decoded = malloc((size_t)outer_len);
    if (!decoded) { free(input); return 1; }
    unsigned int actual = outer_len;
    int rc = BZ2_bzBuffToBuffDecompress((char *)decoded, &actual,
                     (char *)(input + 12), (unsigned int)((size_t)flen - 12), 0, 0);
    if (rc != BZ_OK || actual != outer_len || actual < 12 ||
        memcmp(decoded, "fioq", 4) != 0 ||
        outer_w != u16le(decoded + 4) || outer_h != u16le(decoded + 6) ||
        u32le(decoded + 8) != actual - 12u) {
        fprintf(stderr, "%s: corrupt or mismatched texture headers (BZ2 rc=%d)\n", path, rc);
        free(decoded); free(input); return 1;
    }
    printf("{\"file\":\"%s\",\"format\":\"GameMaker BZ2+YYG-QOI\","
           "\"width\":%u,\"height\":%u,\"encoded_bytes\":%u,"
           "\"unpacked_bytes\":%u,\"status\":\"header_validated\"}\n",
           path, (unsigned)outer_w, (unsigned)outer_h,
           (unsigned)(actual - 12u), (unsigned)actual);
    free(decoded); free(input); return 0;
}
int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: texture_probe FILE [FILE...]\n"); return 2; }
    int errors = 0;
    for (int i = 1; i < argc; ++i) errors += probe(argv[i]);
    return errors ? 1 : 0;
}
