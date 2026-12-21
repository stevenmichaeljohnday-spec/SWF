#ifndef SWF_UAPL_H
#define SWF_UAPL_H
#include <stddef.h>
#include <stdint.h>
/* Offline presentation contract. Strings are stable catalogue keys, not display names. */
typedef enum { UAPL_MUSIC, UAPL_ENTRANCE_ART, UAPL_CREST, UAPL_SELECT, UAPL_HUD,
 UAPL_ANNOUNCER_ART, UAPL_RING_NAME, UAPL_RING_PHRASE, UAPL_VICTORY_NAME,
 UAPL_COMMENT_NAME, UAPL_COMMENT_CALL, UAPL_REFEREE, UAPL_CROWD, UAPL_ENVIRONMENT,
 UAPL_IMPACT, UAPL_SPECIAL_AUDIO, UAPL_NARRATIVE } uapl_kind;
typedef enum { UAPL_KEEP_NATIVE, UAPL_KEEP_CURRENT, UAPL_SILENT, UAPL_ASSET, UAPL_CONFLICT } uapl_action;
typedef struct {
 const char *promotion,*era,*arena,*programme,*event,*match_type,*championship,*scenario;
 const char *voice_bank; unsigned year;
} uapl_context;
typedef struct {
 uapl_kind kind; const char *key,*identity,*gimmick; uapl_context context;
} uapl_request;
typedef struct {
 uapl_request match; const char *asset_key; unsigned ticks; int approved;
} uapl_entry;
typedef struct { uapl_action action; const char *asset_key; unsigned ticks; } uapl_result;
/* Identity-required entries must match the exact admitted identity (never donor/base).
 * Generic fallback for a gimmick must be explicitly declared by leaving gimmick empty.
 * For missing names, silent hold. Other missing events preserve the native route except
 * narrative, which is always opt-in. KEEP_CURRENT means retain only the same owner's
 * existing presentation, never inherit a different wrestler. CONFLICT = no override
 * (silent hold for names). No playback or gameplay mutation in this module. */
uapl_result uapl_resolve(const uapl_entry *rows,size_t n,const uapl_request *request);
unsigned uapl_ceremony_ticks(double seconds);
#endif
