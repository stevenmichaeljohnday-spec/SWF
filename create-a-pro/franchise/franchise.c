#include "franchise.h"
#include <stdlib.h>
#include <string.h>
/* Open addressing avoids the quadratic searches of a linear 10K roster. */
static uint64_t mix64(uint64_t x) {
 x^=x>>30;x*=UINT64_C(0xbf58476d1ce4e5b9);
 x^=x>>27;x*=UINT64_C(0x94d049bb133111eb);return x^(x>>31);
}
static size_t table_size(size_t n) {
 size_t size=16;
 if(n>SIZE_MAX/2u)return 0;
 while(size<n*2u){if(size>SIZE_MAX/2u)return 0;size*=2u;}
 return size;
}
swf_status swf_catalog_init(swf_catalog *c,size_t identities,size_t configs) {
 if(!c)return SWF_ERR_NULL;
 memset(c,0,sizeof(*c));
 if(!identities||!configs||identities>SIZE_MAX/sizeof(swf_identity)||
    configs>SIZE_MAX/sizeof(swf_configuration))return SWF_ERR_ARGUMENT;
 size_t hi=table_size(identities),hc=table_size(configs);
 if(!hi||!hc||hi>SIZE_MAX/sizeof(size_t)||hc>SIZE_MAX/sizeof(size_t))return SWF_ERR_ARGUMENT;
 c->identities=calloc(identities,sizeof(*c->identities));
 c->configs=calloc(configs,sizeof(*c->configs));
 c->identity_hash=calloc(hi,sizeof(size_t));
 c->config_hash=calloc(hc,sizeof(size_t));
 if(!c->identities||!c->configs||!c->identity_hash||!c->config_hash){
  swf_catalog_destroy(c);return SWF_ERR_ALLOC;
 }
 c->identity_capacity=identities;c->config_capacity=configs;
 c->identity_hash_capacity=hi;c->config_hash_capacity=hc;return SWF_OK;
}
void swf_catalog_destroy(swf_catalog *c){
 if(!c)return;
 free(c->identities);free(c->configs);free(c->identity_hash);free(c->config_hash);
 memset(c,0,sizeof(*c));
}
static size_t identity_position(const swf_catalog *c,uint64_t id){
 size_t mask=c->identity_hash_capacity-1u,pos=(size_t)(mix64(id)&mask);
 while(c->identity_hash[pos]&&c->identities[c->identity_hash[pos]-1].performer_id!=id)
  pos=(pos+1u)&mask;
 return pos;
}
static size_t config_position(const swf_catalog *c,uint32_t id){
 size_t mask=c->config_hash_capacity-1u,pos=(size_t)(mix64(id)&mask);
 while(c->config_hash[pos]&&c->configs[c->config_hash[pos]-1].config_id!=id)
  pos=(pos+1u)&mask;
 return pos;
}
const swf_identity *swf_find_identity(const swf_catalog *c,uint64_t id){
 if(!c||!c->identity_hash||id==SWF_IDENTITY_NONE)return NULL;
 size_t p=identity_position(c,id);
 return c->identity_hash[p]?&c->identities[c->identity_hash[p]-1]:NULL;
}
const swf_configuration *swf_find_config(const swf_catalog *c,uint32_t id){
 if(!c||!c->config_hash||id==SWF_CONFIG_NONE)return NULL;
 size_t p=config_position(c,id);
 return c->config_hash[p]?&c->configs[c->config_hash[p]-1]:NULL;
}
swf_configuration *swf_find_config_mut(swf_catalog *c,uint32_t id){
 return (swf_configuration*)swf_find_config(c,id);
}
swf_status swf_register_identity(swf_catalog *c,uint64_t id,const char *name){
 if(!c||!c->identities||!c->identity_hash)return SWF_ERR_NULL;
 if(id==SWF_IDENTITY_NONE||!name||!*name)return SWF_ERR_ARGUMENT;
 size_t len=strlen(name);if(len>=CAP0_NAME_MAX)return SWF_ERR_ARGUMENT;
 if(swf_find_identity(c,id))return SWF_ERR_DUPLICATE;
 if(c->identity_count==c->identity_capacity)return SWF_ERR_CAPACITY;
 size_t index=c->identity_count++;
 c->identities[index].performer_id=id;
 memcpy(c->identities[index].canonical_name,name,len+1);
 c->identity_hash[identity_position(c,id)]=index+1u;
 return SWF_OK;
}
static bool masks_valid(uint32_t games,uint32_t feds){
 return games&&feds&&!(games&~SWF_GAME_ALL)&&!(feds&~SWF_FED_ALL);
}
static bool period_valid(uint16_t first,uint16_t last){
 return first>=1900&&last>=first&&last<=2200;
}
swf_status swf_add_configuration(swf_catalog *c,uint32_t id,uint64_t performer,
 const cap0_wrestler *source,uint16_t first,uint16_t last,
 uint32_t games,uint32_t feds,uint64_t asset_pack){
 if(!c||!c->configs||!c->config_hash)return SWF_ERR_NULL;
 if(!source||id==SWF_CONFIG_NONE||!period_valid(first,last)||
    !masks_valid(games,feds))return SWF_ERR_ARGUMENT;
 if(!swf_find_identity(c,performer))return SWF_ERR_NOT_FOUND;
 if(swf_find_config(c,id))return SWF_ERR_DUPLICATE;
 if(c->config_count==c->config_capacity)return SWF_ERR_CAPACITY;
 if(cap0_validate(source,false)!=CAP0_SUCCESS)return SWF_ERR_INVALID_SOURCE;
 if(id<CAP0_STOCK_ROSTER&&
    (source->origin!=CAP0_ORIGIN_STOCK||source->id!=id))return SWF_ERR_INVALID_SOURCE;
 size_t index=c->config_count++;
 swf_configuration *dest=&c->configs[index];
 dest->config_id=id;dest->performer_id=performer;dest->parent_config_id=SWF_CONFIG_NONE;
 dest->first_year=first;dest->last_year=last;
 dest->game_mask=games;dest->federation_mask=feds;dest->asset_pack_id=asset_pack;
 dest->wrestler=*source;dest->wrestler.id=id;
 if(source->id!=id){
  dest->wrestler.origin=CAP0_ORIGIN_DUPLICATED;
  dest->wrestler.original_slot=UINT16_MAX;
  dest->wrestler.parent_id=source->id;
  dest->wrestler.assets.animation_mapped=false;
  dest->wrestler.assets.collision_verified=false;
  dest->wrestler.assets.visually_certified=false;
 }
 c->config_hash[config_position(c,id)]=index+1u;
 return SWF_OK;
}
swf_status swf_duplicate_configuration(swf_catalog *c,uint32_t from,uint32_t to,
 uint16_t first,uint16_t last,uint32_t games,uint32_t feds){
 if(!c)return SWF_ERR_NULL;
 const swf_configuration *src=swf_find_config(c,from);
 if(!src)return SWF_ERR_NOT_FOUND;
 swf_status result=swf_add_configuration(c,to,src->performer_id,&src->wrestler,
                                        first,last,games,feds,src->asset_pack_id);
 if(result!=SWF_OK)return result;
 swf_configuration *dest=swf_find_config_mut(c,to);
 dest->parent_config_id=from;dest->wrestler.parent_id=from;
 dest->wrestler.origin=CAP0_ORIGIN_DUPLICATED;
 dest->wrestler.original_slot=UINT16_MAX;
 dest->wrestler.assets.animation_mapped=false;
 dest->wrestler.assets.collision_verified=false;
 dest->wrestler.assets.visually_certified=false;
 return SWF_OK;
}
swf_status swf_set_membership(swf_catalog *c,uint32_t id,uint32_t games,uint32_t feds){
 if(!c)return SWF_ERR_NULL;
 if(!masks_valid(games,feds))return SWF_ERR_ARGUMENT;
 swf_configuration *config=swf_find_config_mut(c,id);
 if(!config)return SWF_ERR_NOT_FOUND;
 config->game_mask=games;config->federation_mask=feds;return SWF_OK;
}
size_t swf_count_for_game(const swf_catalog *c,uint32_t games){
 if(!c)return 0;
 size_t count=0;for(size_t i=0;i<c->config_count;i++)
  if(c->configs[i].game_mask&games)count++;
 return count;
}
size_t swf_count_for_federation(const swf_catalog *c,uint32_t feds){
 if(!c)return 0;
 size_t count=0;for(size_t i=0;i<c->config_count;i++)
  if(c->configs[i].federation_mask&feds)count++;
 return count;
}
size_t swf_catalog_memory_bytes(const swf_catalog *c){
 if(!c)return 0;
 return c->identity_capacity*sizeof(swf_identity)+
        c->config_capacity*sizeof(swf_configuration)+
        (c->identity_hash_capacity+c->config_hash_capacity)*sizeof(size_t);
}
