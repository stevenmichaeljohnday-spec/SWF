#ifndef SWF_TITLE_LOOKUP_H
#define SWF_TITLE_LOOKUP_H
#include <stddef.h>
/* Read-only historical titles research API. Never feeds live match rules
 * until sources are verified and separately authorized. */
typedef enum {
  SWF_TITLE_ERROR=-1,
  SWF_TITLE_UNKNOWN=0,
  SWF_TITLE_HOLDER=1,
  SWF_TITLE_TRANSITION=2
} swf_title_status;
typedef struct {
    swf_title_status status;
    unsigned candidate_count;
    char holder[2][128];
    char source_url[256];
    int partial_coverage;
} swf_title_result;
/* date must be YYYY-MM-DD. Only SQLite OPEN_READONLY is used. */
int swf_title_lookup(const char *database, const char *title_code,
                     const char *date, swf_title_result *result);
#endif
