/* CP501: independent strict source-overlay record validator.
 * Validates generated numeric machine records, not actual combat/move semantics.
 */
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SOURCE_SPRITES 18893u
#define COLUMNS 9u

static bool parse_line(const char *line, uint32_t out[COLUMNS]) {
    const char *p = line;
    for (size_t column = 0; column < COLUMNS; ++column) {
        if (*p < '0' || *p > '9') return false;
        uint64_t value = 0;
        while (*p >= '0' && *p <= '9') {
            value = value * 10u + (uint64_t)(unsigned)(*p - '0');
            if (value > UINT32_MAX) return false;
            ++p;
        }
        out[column] = (uint32_t)value;
        if (column + 1u < COLUMNS) {
            if (*p != '\t') return false;
            ++p;
        }
    }
    return *p == '\n' || *p == '\0' || (*p == '\r' && p[1] == '\n');
}

static bool verify_line(const uint32_t v[COLUMNS], uint32_t expected) {
    const bool same_frames = v[3] == v[4];
    return v[0] == expected && v[1] < SOURCE_SPRITES && v[2] < SOURCE_SPRITES &&
           v[1] != v[2] && v[3] > 0u && v[4] > 0u && v[3] < 20000u &&
           v[4] < 20000u && v[5] <= 10u && v[6] <= 10u &&
           v[7] <= 1u && v[8] <= 1u && v[7] == (uint32_t)same_frames;
}

static int validate_file(const char *path) {
    FILE *file = fopen(path, "rb");
    if (file == NULL) { perror("open"); return 1; }
    bool seen_overlay[SOURCE_SPRITES] = { false };
    char line[256];
    uint32_t count = 0, same = 0, differing = 0, speeds_equal = 0;
    uint64_t frame_links = 0;
    while (fgets(line, (int)sizeof(line), file) != NULL) {
        uint32_t v[COLUMNS] = { 0 };
        if (strchr(line, '\n') == NULL || !parse_line(line, v) ||
            !verify_line(v, count) || seen_overlay[v[2]]) {
            (void)fprintf(stderr, "SWF_CP501_RECORD_FAIL row=%" PRIu32 "\n", count);
            (void)fclose(file);
            return 1;
        }
        seen_overlay[v[2]] = true;
        if (v[7] != 0u) {
            ++same;
            frame_links += v[3];
        } else {
            ++differing;
        }
        speeds_equal += v[8];
        ++count;
    }
    const bool io_error = ferror(file) != 0;
    const int close_code = fclose(file);
    if (count == 0u || io_error || close_code != 0) return 1;
    (void)printf("SWF_CP501_NATIVE_OVERLAY_INDEX_PASS pairs=%" PRIu32
                 " same=%" PRIu32 " differing=%" PRIu32
                 " aligned_frames=%" PRIu64 " speed_matches=%" PRIu32 "\n",
                 count, same, differing, frame_links, speeds_equal);
    return 0;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        (void)fprintf(stderr, "usage: verify_overlay_catalogue FILE.tsv\n");
        return 2;
    }
    return validate_file(argv[1]);
}
