#ifndef SWF_CP463_ROSTER_RECONCILE_H
#define SWF_CP463_ROSTER_RECONCILE_H
#include <stddef.h>
#include <stdint.h>

/* Non-invasive, opt-in roster/asset registry. Does NOT modify game data.
 * A canonical identity key is a reviewed mapping, NOT a name-search guess.
 * Source performer IDs are aliases and never overwrite native runtime IDs. */
#define SWF463_MASTER_CAP 256u
#define SWF463_CONFIG_CAP 512u
#define SWF463_ASSET_CAP 1024u
#define SWF463_KEY_LEN 48u
#define SWF463_ROLE_LEN 48u

typedef enum {SWF463_ART=1,SWF463_ANIMATION=2,SWF463_MECHANIC=3,
              SWF463_PRESENTATION=4} swf463_kind;
typedef enum {SWF463_INVALID=-1,SWF463_UNREVIEWED=-2,SWF463_CONFLICT=-3,
              SWF463_FULL=-4,SWF463_NOT_FOUND=-5,
              SWF463_CREATED=0,SWF463_SOURCE_REPEAT=1,SWF463_PIXEL_DUPLICATE=2,
              SWF463_VARIANT=3,SWF463_NEW_MECHANIC_REVIEW=4} swf463_result;

typedef struct {
 char canonical_key[SWF463_KEY_LEN];
 /* Flags are evidence supplied by an approved catalogue, not inferred. */
 uint8_t historical_identity_reviewed;
 uint8_t original_1991_roster_member;
} swf463_master;
typedef struct {
 char canonical_key[SWF463_KEY_LEN];
 uint32_t library_id,source_config_id;
 uint64_t source_performer_id;
 uint8_t identity_link_reviewed;
} swf463_config;
typedef struct {
 char canonical_key[SWF463_KEY_LEN];
 char semantic_role[SWF463_ROLE_LEN];
 uint32_t library_id,source_asset_id,source_config_id;
 swf463_kind kind;
 /* Byte-content digest of original asset; cannot certify visual equivalence. */
 uint8_t sha256[32];
 uint8_t source_provenance_reviewed;
 uint8_t semantic_role_reviewed;
 /* A mechanic is never marked playable from reconciliation alone. */
} swf463_asset;
typedef struct {
 swf463_master masters[SWF463_MASTER_CAP];
 swf463_config configs[SWF463_CONFIG_CAP];
 swf463_asset assets[SWF463_ASSET_CAP];
 size_t master_count,config_count,asset_count;
} swf463_catalog;

swf463_result swf463_add_master(swf463_catalog *cat,const swf463_master *master);
swf463_result swf463_link_config(swf463_catalog *cat,const swf463_config *config);
swf463_result swf463_ingest_asset(swf463_catalog *cat,const swf463_asset *asset);
/* 0 = exact canonical mapping exists; -1 = unresolved identity. */
int swf463_lookup_config(const swf463_catalog *cat,uint32_t library_id,
 uint32_t source_config_id,const char **canonical_key);
#endif
