# CP345 native Royal Rumble rope-pressure integration

This public repository holds the exact **pure C decision module** compiled by the current local native engine. The private engine runtime, sprites, arena assets and framebuffer are distributed in the consolidated checkpoint, not the public repository.

## Real native call sites

- `src/modhooks.c::eng_throw_out` (private native): when `swf_rr_ropes_only(st->rr_event.enabled, st->g161 & 1u)` holds, call `swf_rr_rope_attempt(v->x >> 16, ring_xmin_of(v), ring_xmax_of(v), v->hp, v->hp_max)`.
- At `SWF_RR_ROPE_EXIT`, set `v->throw_pend = 2`; when the slam impact lands, existing `eng_anim_tick` calls `eng_throw_arc`; outside flight lands through `eng_land_outside`; native `0x68` handler triggers the `0x7A` elimination walkout; native `eng_rumble_slot_free` frees the object and ticker excludes it.
- At `SWF_RR_ROPE_RESIST`, retain the normal slam result without declaring elimination.
- `src/modhooks.c::eng_throw_arc` fixes the inward-velocity bug by assigning **both magnitude and outward sign** to the launched victim's `vx`. The earlier magnitude-only adjustment could leave an outward-looking animation that returned toward the ring.
- `src/main.c` CP345 harness starts one genuine paired backdrop at the actual rope edge. It **does not inject** eliminated flags, victory states or walkout. The surrounding native engine must produce those.
- No new artwork; existing WrestleFest ring and CP344 Royal Rumble apron are preserved.

## Local verification

- `vulnerable`: 25/100 HP at the right rope -> natural slam impact -> outward flight -> outside landing -> elimination walkout.
- `resistant`: 100/100 HP at the same rope -> resisted, no elimination.
- `centre`: 25/100 HP in the ring centre -> normal slam, no elimination.
- `./wfengine --selftest --frames 1200`: unchanged legacy digest `74c7ed06cbd31352`.
- Native frame captures are supplied in the private checkpoint.

## Incomplete

One controlled *attack setup* demonstrates genuine physics after contact; unassisted AI targeting/elimination across full matches is **not** yet accepted. Signature animations, multi-wrestler elimination, and end-to-end Arcade/Universe wiring remain to be developed and visually tested.
