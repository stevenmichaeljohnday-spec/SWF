#include "cap0.h"
#include <string.h>
/* Immutable CAP0 defaults: neutral dimensions and 12-wrestler generic move map. */
const cap0_template cap0_master = {
 .physique = {1000,1000,1000,1000,1000,1000,1000,1000},
 .combat = {
  .input_to_move = {
   0x00,0x72,0xFF,0x2D,0x2D,0x2D,0x05,0x05,
   0x05,0x06,0x06,0xFF,0x2E,0x2E,0xFF,0x08,
   0x48,0x22,0x0A,0x48,0x0A,0x0E,0x48,0xFF,
   0x29,0x29,0x29,0x15,0x17,0x15,0x24,0x24,
   0x24,0x24,0x24,0x24,0x26,0x26,0x26,0x19,
   0x19,0x19,0x1B,0x1B,0x1B,0x0C,0x0F,0x0C,
   0x1C,0x1D,0xFF,0x1E,0x1E,0x1E,0x0A,0x10,
   0xFF,0x39,0x1C,0x1C,0x00,0x72,0xFF,0xFF
  },
  .animation_flags=CAP_REQUIRED_INPUT_FLAGS,
  .signature_move=UINT16_MAX, .finisher_move=UINT16_MAX,
  .entrance_animation=UINT16_MAX, .victory_animation=UINT16_MAX,
  .ai_aggression_permille=500, .ai_grapple_permille=500,
  .style=CAP0_STYLE_GENERIC
 }
};
static cap0_result text_copy(char *dst, size_t size, const char *src) {
 if (!dst || !src) return CAP0_ERR_NULL;
 const size_t len = strlen(src);
 if (!len || len >= size) return CAP0_ERR_TEXT_TOO_LONG;
 memcpy(dst,src,len+1); return CAP0_SUCCESS;
}
cap0_result cap0_registry_init(cap0_registry *r,cap0_wrestler *storage,size_t capacity) {
 if (!r || (!storage && capacity)) return CAP0_ERR_NULL;
 if (capacity>SIZE_MAX/sizeof(cap0_wrestler)) return CAP0_ERR_INVALID;
 r->items=storage; r->count=0; r->capacity=capacity; return CAP0_SUCCESS;
}
const cap0_wrestler *cap0_find(const cap0_registry *r,uint32_t id) {
 if (!r || (!r->items && r->count)) return NULL;
 for (size_t i=0;i<r->count;i++) if(r->items[i].id==id) return &r->items[i];
 return NULL;
}
static cap0_result reserve(cap0_registry *r,uint32_t id) {
 if (!r || (!r->items && r->capacity)) return CAP0_ERR_NULL;
 if (id==CAP0_ID_NONE) return CAP0_ERR_INVALID;
 if (cap0_find(r,id)) return CAP0_ERR_DUPLICATE_ID;
 if (r->count>=r->capacity) return CAP0_ERR_FULL;
 return CAP0_SUCCESS;
}
static cap0_wrestler neutral(uint32_t id,cap0_origin origin) {
 cap0_wrestler w; memset(&w,0,sizeof(w));
 w.id=id; w.parent_id=CAP0_ID_NONE; w.template_version=CAP0_TEMPLATE_VERSION;
 w.original_slot=UINT16_MAX; w.origin=origin;
 w.physique=cap0_master.physique; w.combat=cap0_master.combat;
 return w;
}
cap0_result cap0_spawn(cap0_registry *r,uint32_t id,const char *name,cap0_wrestler **out) {
 if(out)*out=NULL;
 if(id<CAP0_STOCK_ROSTER) return CAP0_ERR_BAD_STOCK_ID;
 cap0_result result=reserve(r,id); if(result!=CAP0_SUCCESS)return result;
 cap0_wrestler w=neutral(id,CAP0_ORIGIN_NEW);
 result=text_copy(w.name,sizeof(w.name),name);if(result!=CAP0_SUCCESS)return result;
 r->items[r->count++]=w;if(out)*out=&r->items[r->count-1];return CAP0_SUCCESS;
}
cap0_result cap0_import_stock(cap0_registry *r,uint16_t slot,const char *name,
                              const uint8_t moves[CAP0_MOVE_SLOTS],cap0_wrestler **out) {
 if(out)*out=NULL;
 if(slot>=CAP0_STOCK_ROSTER)return CAP0_ERR_BAD_STOCK_ID;
 if(!moves)return CAP0_ERR_NULL;
 cap0_result result=reserve(r,slot);if(result!=CAP0_SUCCESS)return result;
 cap0_wrestler w=neutral(slot,CAP0_ORIGIN_STOCK);w.original_slot=slot;
 memcpy(w.combat.input_to_move,moves,CAP0_MOVE_SLOTS);
 result=text_copy(w.name,sizeof(w.name),name);if(result!=CAP0_SUCCESS)return result;
 r->items[r->count++]=w;if(out)*out=&r->items[r->count-1];return CAP0_SUCCESS;
}
cap0_result cap0_import_stock_snapshot(cap0_registry *r,
                                       const cap0_stock_snapshot *snap,cap0_wrestler **out) {
 if(out)*out=NULL;
 if(!snap || !snap->original_move_map)return CAP0_ERR_NULL;
 if(snap->original_slot>=CAP0_STOCK_ROSTER)return CAP0_ERR_BAD_STOCK_ID;
 cap0_result result=reserve(r,snap->original_slot);if(result!=CAP0_SUCCESS)return result;
 cap0_wrestler w=neutral(snap->original_slot,CAP0_ORIGIN_STOCK);
 w.original_slot=snap->original_slot;w.physique=snap->physique;
 w.combat=snap->combat;w.assets=snap->assets;
 memcpy(w.combat.input_to_move,snap->original_move_map,CAP0_MOVE_SLOTS);
 result=text_copy(w.name,sizeof(w.name),snap->name);if(result!=CAP0_SUCCESS)return result;
 result=cap0_validate(&w,false);if(result!=CAP0_SUCCESS)return result;
 r->items[r->count++]=w;if(out)*out=&r->items[r->count-1];return CAP0_SUCCESS;
}
cap0_result cap0_duplicate_as(cap0_registry *r,uint32_t source,uint32_t id,
                              const char *name,cap0_wrestler **out) {
 if(out)*out=NULL;
 if(id<CAP0_STOCK_ROSTER)return CAP0_ERR_BAD_STOCK_ID;
 cap0_result result=reserve(r,id);if(result!=CAP0_SUCCESS)return result;
 const cap0_wrestler *original=cap0_find(r,source);if(!original)return CAP0_ERR_NOT_FOUND;
 cap0_wrestler w=*original; /* No writable state or move arrays are shared. */
 w.id=id;w.parent_id=source;w.origin=CAP0_ORIGIN_DUPLICATED;w.original_slot=UINT16_MAX;
 w.assets.animation_mapped=false;w.assets.collision_verified=false;
 w.assets.visually_certified=false;
 result=text_copy(w.name,sizeof(w.name),name);if(result!=CAP0_SUCCESS)return result;
 r->items[r->count++]=w;if(out)*out=&r->items[r->count-1];return CAP0_SUCCESS;
}
cap0_result cap0_set_gimmick(cap0_wrestler *w,const char *text) {
 if(!w)return CAP0_ERR_NULL;return text_copy(w->gimmick,sizeof(w->gimmick),text);
}
cap0_result cap0_set_sprite(cap0_wrestler *w,const char *path,uint32_t frames) {
 if(!w)return CAP0_ERR_NULL;
 if(!frames)return CAP0_ERR_INVALID;
 const cap0_result result=text_copy(w->assets.sprite_sheet,sizeof(w->assets.sprite_sheet),path);
 if(result!=CAP0_SUCCESS)return result;
 w->assets.sprite_frames=frames;w->assets.animation_mapped=false;
 w->assets.collision_verified=false;w->assets.visually_certified=false;
 return CAP0_SUCCESS;
}
cap0_result cap0_validate(const cap0_wrestler *w,bool release) {
 if(!w)return CAP0_ERR_NULL;
 if(w->id==CAP0_ID_NONE || !w->name[0] || w->template_version!=CAP0_TEMPLATE_VERSION)
  return CAP0_ERR_INVALID;
 if(w->origin==CAP0_ORIGIN_STOCK) {
  if(w->id>=CAP0_STOCK_ROSTER || w->original_slot!=w->id)return CAP0_ERR_BAD_STOCK_ID;
 } else if(w->id<CAP0_STOCK_ROSTER || w->original_slot!=UINT16_MAX)
  return CAP0_ERR_BAD_STOCK_ID;
 const cap0_physics *p=&w->physique;
 const uint16_t values[]={p->walk_x_permille,p->walk_z_permille,p->run_permille,
  p->acceleration_permille,p->mass_permille,p->height_permille,p->stamina_permille,
  p->recovery_permille};
 for(size_t i=0;i<sizeof(values)/sizeof(values[0]);i++)
  if(values[i]<100 || values[i]>4000)return CAP0_ERR_INVALID;
 if(w->combat.style>CAP0_STYLE_GIANT || w->combat.ai_aggression_permille>1000 ||
    w->combat.ai_grapple_permille>1000)return CAP0_ERR_INVALID;
 if(!release)return CAP0_SUCCESS;
 if(!w->assets.sprite_frames || !w->assets.sprite_sheet[0] ||
    !w->assets.animation_mapped || !w->assets.collision_verified ||
    !w->assets.visually_certified ||
    (w->combat.animation_flags&CAP_COMPLETE_FLAGS)!=CAP_COMPLETE_FLAGS)
  return CAP0_ERR_NOT_READY;
 return CAP0_SUCCESS;
}
