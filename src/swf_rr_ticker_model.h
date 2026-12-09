#ifndef SWF_RR_TICKER_MODEL_H
#define SWF_RR_TICKER_MODEL_H
#include <stddef.h>
#include <stdint.h>
/* Shared by native renderer and independent C tests. */
typedef struct {
    int wrestler_id;
    int player_port;              /* -1 = CPU, 0..3 = human controller */
    const char *display_name;     /* current selected gimmick/identity */
} swf_rr_ticker_member;
size_t swf_rr_ticker_text(char *out, size_t cap,
                          const swf_rr_ticker_member *people, size_t count);
unsigned swf_rr_ticker_scroll_px(uint32_t frame, size_t text_length,
                                 unsigned frames_per_pixel);
#endif
