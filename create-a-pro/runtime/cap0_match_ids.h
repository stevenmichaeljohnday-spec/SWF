#ifndef SWF_CAP0_MATCH_IDS_H
#define SWF_CAP0_MATCH_IDS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* CP390: permanent wrestler, era configuration and temporary engine package
 * IDs are distinct. Match actor indexes remain engine-local, not roster IDs. */
#define CAP0_MATCH_NO_PERFORMER UINT64_MAX
#define CAP0_MATCH_NO_CONFIG UINT32_MAX
#define CAP0_MATCH_STOCK_COUNT 12u
typedef enum {
 CAP0_MATCH_OK=0, CAP0_MATCH_NULL, CAP0_MATCH_RANGE, CAP0_MATCH_INVALID,
 CAP0_MATCH_OCCUPIED, CAP0_MATCH_NOT_FOUND, CAP0_MATCH_STALE, CAP0_MATCH_ALIAS
} cap0_match_result;
typedef struct {
 uint64_t performer_id;
 uint32_t config_id, package_id, generation;
 bool occupied;
} cap0_match_actor;
typedef struct {
 cap0_match_actor *actors;
 size_t capacity, count;
} cap0_match_session;
typedef struct { uint32_t actor, generation; } cap0_match_ticket;
cap0_match_result cap0_match_init(cap0_match_session *,cap0_match_actor *,size_t);
cap0_match_result cap0_match_bind(cap0_match_session *,size_t,uint64_t,uint32_t,uint32_t,cap0_match_ticket *);
cap0_match_result cap0_match_unbind(cap0_match_session *,cap0_match_ticket);
const cap0_match_actor *cap0_match_get(const cap0_match_session *,cap0_match_ticket);
int cap0_match_resolve(const cap0_match_session *,size_t,int);
size_t cap0_match_count(const cap0_match_session *);
void cap0_match_end(cap0_match_session *);
void cap0_native_match_attach(const cap0_match_session *);
void cap0_native_match_detach(void);
int cap0_native_actor_resolve(unsigned actor,int original_wrestler_id);
#endif
