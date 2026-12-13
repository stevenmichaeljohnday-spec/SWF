#ifndef SWF_DYNAMIC_PACKAGES_H
#define SWF_DYNAMIC_PACKAGES_H
#include <stddef.h>
#include <stdint.h>
/* Generic sparse, stable-address owner of independently allocated records.
 * No ENG_WS_EXT_MAX or other predefined count is used.
 * Lifetime: store_remove/clear/destroy must not run while a caller holds
 * pointers into the corresponding record. Single-threaded game-loop use. */
typedef struct cap_pkg_node cap_pkg_node;
typedef void (*cap_pkg_dispose_fn)(void *record, void *context);
typedef struct {
    cap_pkg_node *buckets;
    size_t buckets_count, count, payload_size;
    cap_pkg_dispose_fn dispose;
    void *context;
} cap_pkg_store;
/* Return 0 on success, nonzero on invalid arguments or allocation failure. */
int cap_pkg_store_init(cap_pkg_store *store, size_t record_size,
                       cap_pkg_dispose_fn dispose, void *context);
void *cap_pkg_store_find(const cap_pkg_store *store, uint32_t id);
/* On allocation failure returns NULL; existing entries stay intact. */
void *cap_pkg_store_acquire(cap_pkg_store *store, uint32_t id);
/* Returns 1 if entry removed; 0 if absent/invalid. */
int cap_pkg_store_remove(cap_pkg_store *store, uint32_t id);
void cap_pkg_store_clear(cap_pkg_store *store);
void cap_pkg_store_destroy(cap_pkg_store *store);
size_t cap_pkg_store_count(const cap_pkg_store *store);
size_t cap_pkg_store_index_bytes(const cap_pkg_store *store);
#endif
