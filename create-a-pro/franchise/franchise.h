#ifndef SWF_FRANCHISE_H
#define SWF_FRANCHISE_H
#include "../cap0/cap0.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
/* Distinguish permanent performers from era/gimmick configurations. */
#define SWF_GAME_1 (1u<<0)
#define SWF_GAME_2 (1u<<1)
#define SWF_GAME_ULTIMATE (1u<<2)
#define SWF_GAME_ALL (SWF_GAME_1|SWF_GAME_2|SWF_GAME_ULTIMATE)
#define SWF_FED_WWF (1u<<0)
#define SWF_FED_WCW (1u<<1)
#define SWF_FED_ECW (1u<<2)
#define SWF_FED_NJPW (1u<<3)
#define SWF_FED_AJPW (1u<<4)
#define SWF_FED_ALL (SWF_FED_WWF|SWF_FED_WCW|SWF_FED_ECW|SWF_FED_NJPW|SWF_FED_AJPW)
#define SWF_CONFIG_NONE UINT32_MAX
#define SWF_IDENTITY_NONE UINT64_MAX
#define SWF_CATALOG_SCHEMA 1u
typedef enum {
 SWF_OK=0,SWF_ERR_NULL,SWF_ERR_ARGUMENT,SWF_ERR_DUPLICATE,
 SWF_ERR_CAPACITY,SWF_ERR_NOT_FOUND,SWF_ERR_ALLOC,SWF_ERR_INVALID_SOURCE
} swf_status;
typedef struct {
 uint64_t performer_id;
 char canonical_name[CAP0_NAME_MAX];
} swf_identity;
typedef struct {
 uint32_t config_id;
 uint64_t performer_id;
 uint32_t parent_config_id;
 uint16_t first_year,last_year;
 uint32_t game_mask,federation_mask;
 uint64_t asset_pack_id;
 cap0_wrestler wrestler;
} swf_configuration;
typedef struct {
 swf_identity *identities;
 swf_configuration *configs;
 size_t identity_count,config_count,identity_capacity,config_capacity;
 size_t *identity_hash,*config_hash;
 size_t identity_hash_capacity,config_hash_capacity;
} swf_catalog;
swf_status swf_catalog_init(swf_catalog *,size_t,size_t);
void swf_catalog_destroy(swf_catalog *);
const swf_identity *swf_find_identity(const swf_catalog *,uint64_t);
const swf_configuration *swf_find_config(const swf_catalog *,uint32_t);
swf_configuration *swf_find_config_mut(swf_catalog *,uint32_t);
swf_status swf_register_identity(swf_catalog *,uint64_t,const char *);
swf_status swf_add_configuration(swf_catalog *,uint32_t,uint64_t,const cap0_wrestler *,
                                 uint16_t,uint16_t,uint32_t,uint32_t,uint64_t);
swf_status swf_duplicate_configuration(swf_catalog *,uint32_t,uint32_t,
                                       uint16_t,uint16_t,uint32_t,uint32_t);
swf_status swf_set_membership(swf_catalog *,uint32_t,uint32_t,uint32_t);
size_t swf_count_for_game(const swf_catalog *,uint32_t);
size_t swf_count_for_federation(const swf_catalog *,uint32_t);
size_t swf_catalog_memory_bytes(const swf_catalog *);
#endif
