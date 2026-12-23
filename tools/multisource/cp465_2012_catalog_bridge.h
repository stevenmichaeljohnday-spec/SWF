#ifndef SWF_CP465_2012_CATALOG_BRIDGE_H
#define SWF_CP465_2012_CATALOG_BRIDGE_H
#include "cp464_2012_intake.h"
/* CP465 uses project-local reviewed source registrations, NOT native 2012 game
 * actor/config IDs or licensed 1991 slots. No gameplay or move inheritance. */
#define SWF465_LOCAL_LIBRARY 2012u
#define SWF465_CONFIG_BASE 20120001u
#define SWF465_PERFORMER_BASE UINT64_C(0x2012000000000000)
typedef struct {
 uint8_t status[SWF464_SOURCE_ACTORS];
 uint32_t staged_config_ids[SWF464_SOURCE_ACTORS];
 size_t original_1991_masters_linked, existing_source_variants, pending_new_masters;
 size_t source_art_refs_registered;
 uint8_t gameplay_enabled, native_move_inheritance_enabled;
} swf465_plan;
/* Transactional: rejects any corruption without changing original catalogue.
 * Eight source-art archives get reference-only aliases; 30 new identities stay
 * pending and cannot be mistaken for approved/independent playable wrestlers. */
int swf465_reconcile_2012(swf463_catalog *catalog,
 const swf464_source_actor *actors,size_t count,swf465_plan *plan);
#endif
