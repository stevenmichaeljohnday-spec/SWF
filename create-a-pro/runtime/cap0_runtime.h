#ifndef SWF_CAP0_RUNTIME_H
#define SWF_CAP0_RUNTIME_H
#include "../cap0/cap0.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* CP388: opt-in match-slot adapter. No runtime callbacks into 68k or renderer. */
#define CAP0_RT_MOVES (1u<<0)
#define CAP0_RT_STATS (1u<<1)
#define CAP0_RT_SUPPORTED (CAP0_RT_MOVES|CAP0_RT_STATS)
typedef enum {
 CAP0_RT_OK=0, CAP0_RT_NULL, CAP0_RT_RANGE, CAP0_RT_INVALID,
 CAP0_RT_UNCERTIFIED, CAP0_RT_OCCUPIED, CAP0_RT_NOT_FOUND,
 CAP0_RT_STOCK_GUARD
} cap0_rt_status;
typedef struct {
 uint32_t config_id;
 uint8_t rom_base; /* Explicit interim ROM compatibility row, 0..11 */
 uint8_t features;
 bool occupied, certified;
 cap0_wrestler wrestler; /* COMPLETE VALUE COPY, no alias to catalogue */
} cap0_rt_binding;
typedef struct {
 cap0_rt_binding *slots;
 size_t slot_capacity;
 bool preview_mode;
} cap0_runtime;
cap0_rt_status cap0_runtime_init(cap0_runtime *,cap0_rt_binding *,size_t,bool);
cap0_rt_status cap0_runtime_bind(cap0_runtime *,size_t,uint32_t,
                                const cap0_wrestler *,uint8_t,uint8_t);
cap0_rt_status cap0_runtime_unbind(cap0_runtime *,size_t);
const cap0_rt_binding *cap0_runtime_at(const cap0_runtime *,size_t);
int cap0_runtime_move_override(const cap0_runtime *,unsigned,unsigned,unsigned *);
int cap0_runtime_stat_override(const cap0_runtime *,unsigned,const char *,int,int *);
int cap0_runtime_base_override(const cap0_runtime *,unsigned,int *);
/* Bridge hooks used only by a separately opt-in compiled engine adapter. */
void cap0_native_attach(const cap0_runtime *);
void cap0_native_detach(void);
int cap0_native_move_override(unsigned,unsigned,unsigned *);
int cap0_native_stat_override(unsigned,const char *,int,int *);
int cap0_native_base_override(unsigned,int *);
#endif
