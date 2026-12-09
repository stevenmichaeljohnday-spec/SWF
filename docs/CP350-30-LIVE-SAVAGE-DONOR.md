# CP350 — true 30-object native Rumble capacity and 2012 Savage donor audit
9 December 2026. Private native engine baseline: CP349. Golden Master archive unchanged.

## Rumble — native result
- `ENG_MAX_OBJS` raised from 12 to **32 physical eng_obj seats**. The native finite Royal Rumble uses **30** as its simultaneous live cap, regardless of the original six-man rule. Non-finite original mode retains its configured default six-person live cap. The original stock render and match state layout remains testable.
- Native 30-asset stress now admits entrant **30/30 at frame 2519** with accelerated **headless-only** 90-frame entrance intervals and **ZERO controlled slot recycling**. This is a substantial change from CP349's 24 forced fixture recycles; it proves all 30 participants can coexist in the native object pool without inventing eliminations.
- The portable scheduler test separately verifies all 28 queued entrants at 6840 frames (120 seconds at the test scheduler's 57 fps) and no forced releases. Production identity scheduler continues to reject duplicate wrestler IDs; repeating art remains confined to explicit headless fixture.
- Existing old 16-bit per-attacker strike-hit mask cannot identify slots 15..31. The private native engine now preserves stock `eng_obj.hit_mask` and keeps a disjoint `eng_state.hit_extra[32]` ledger beyond the legacy digest state; it is cleared per new attack pose and used by attack collision and mod extra-target scans.
- The original **stock 1200-frame digest** is precisely **74c7ed06cbd31352**, validated after expansion by serializing the historical 12-object state window; expanded objects tested separately.
- Headless-only native snapshot layouts created for 10, 20 and 30 concurrent rendered wrestlers, without changing ring geometry. They show severe overlap/crowding at 30 and legacy presentation badges. These are *static render stress references*, NOT full AI gameplay/organic 30-wrestler match passes.
- Golden Master ring camera/apron/ticker/credit handling not deliberately altered. Full 30-person organic match, frame-rate/performance and elimination/winner lifecycle require further verification.

## Savage — original iOS donor revisited
- Original `donor/savage2012/Randy Savage.zip` verified: **608 SST bitmap assets**.
- Original `wrestlerData.sml` metadata map has **1,093 sprite placements** referencing all 608 source bitmaps.
- `WrestlerAT(1).sml` map contains **269 named animation sequences**; all referenced frame IDs resolve in the bitmap metadata.
- `WrestleStyleList(1).sml` defines **95 shared game-wide move records**, including move type and energy damage. The shared catalogue does **not** prove every entry is equipable to Savage. His donor animation list includes `Diving Elbow Drop` and `Elbow Drop` and paired target reactions.
- Metadata and full 2012 donor source retained in private checkpoint; the public GitHub branch contains no proprietary art/assets.
- CP349 native Savage independent combat, move and throw table gates continue to pass. **Legacy `clone_of:7` ROM/animation fallback remains open; no false full-independence claim**. The audit gives direct source guidance for the next animation conversion.

## Reproduction (private native tree)
```sh
make wfengine CC=clang CFLAGS='-O0 -g -Wno-unused-parameter -Wno-missing-field-initializers'
./wfengine --selftest --frames 1200
SWF_TEST_SAVAGE_IDENTITY=1 ./wfengine --headless --no-front --profile machoking --frames 10
WF_NOINTRO=1 SWF_RR_NATIVE=1 WF_RUMBLE=1 SWF_RR_TEST_30=1 SWF_RR_TEST_FAST=1 WF_CPU1=1 WF_CPU2=1 WF_MODRULES=unlimited_time=1 SWF_RR_TRACE=1 ./wfengine --headless --no-front --frames 3300
python tools/swf_savage2012_donor_audit.py --root donor/savage2012 --out development/CP350/savage_2012_donor_audit.json
clang -Wall -Wextra -Werror -std=c11 -fsanitize=address,undefined -Isrc tests/test_swf_rr_capacity.c src/swf_rr_capacity.c src/swf_rr_event.c -o /tmp/cp350-cap && /tmp/cp350-cap
```
