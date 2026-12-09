/* Super WrestleFest Royal Rumble live ticker presentation model.
 * Data comes from the current match-state participant list. Never from
 * queued entrants, eliminated wrestlers, sprite donors or conceptual art.
 */
#include "swf_rr_ticker_model.h"
#include <stdio.h>
#include <string.h>

size_t swf_rr_ticker_text(char *out, size_t cap,
                          const swf_rr_ticker_member *people, size_t count)
{
    size_t length = 0;
    if (!out || !cap) return 0;
    *out = 0;
    if (!people) return 0;
    for (size_t i = 0; i < count; ++i) {
        char word[112];
        const char *name = people[i].display_name;
        if (!name || !*name) continue;
        if (people[i].player_port >= 0 && people[i].player_port < 4)
            snprintf(word, sizeof word, "   %s P%d  *", name,
                     people[i].player_port + 1);
        else
            snprintf(word, sizeof word, "   %s  *", name);
        size_t add = strlen(word);
        if (add >= cap - length) break;
        memcpy(out + length, word, add + 1);
        length += add;
    }
    return length;
}

unsigned swf_rr_ticker_scroll_px(uint32_t frame, size_t text_length,
                                 unsigned frames_per_pixel)
{
    if (!text_length) return 0;
    if (!frames_per_pixel) frames_per_pixel = 1;
    return (unsigned)((frame / frames_per_pixel) % (text_length * 6u));
}
