# CP349 — Native Savage guards, Rumble pressure diagnostics

## Working base
CP348 consolidated native checkpoint. Original Golden Master and protected arena/ticker untouched.

## Savage: private native package (NOT complete)
- Repacked `mods/machoking/wrestlers/12/stats.json` with explicit six-entry `grid_tmatrix` (bands 0..2 × bank 0/1), values [10,11,12,12,13,13], matching verified compatibility categories initially to avoid unapproved move tuning.
- Native `eng_ws_move8` and `eng_ws_tmatrix` now abort if Savage (id12, "RANDY SAVAGE") has a missing 63-entry move map or his own six-entry throw-category grid; no silent Perfect fallback for these two tables. Other costumes/characters retain their existing behavior.
- Native `SWF_TEST_SAVAGE_IDENTITY=1 --profile machoking` passes: 4/5 sampled independent combat values; 9/63 differing move-map records; 6/6 materialized throw-category records, HP 108. Same-match Savage vs Perfect frame recorded and inspected.
- **Still open:** the active pak still encodes clone-of-7 to supply ROM/animation template, with numerous ROM legacy lookups using `eng_ws_base()`. This is a genuine unresolved dependency. No claim of fully independent Savage.

## Royal Rumble organic lifecycle: meaningful negative result
- Unassisted finite-event 13-identity run at standard six live slots, 130,000 frames, did NOT complete. Six active CPU fighters all reached zero HP, and the entrant queue held because there were no new genuine side-rope eliminations.
- The default behavior remains the CP348 gameplay path. New `swf_rr_target_score` and optional CPU pickup-over-pin behavior are **experimental-only** with `SWF_RR_AI_EXPERIMENT=1` and a genuine `--headless` run; the public portable C module supports reproducible arithmetic and ASAN/UBSAN testing.
- Experiments did NOT resolve the stall: one 130,000-frame test admitted 8/13 and only two organic eliminations. Therefore not promoted to production.
- Native `SWF_RR_DIAG=1 SWF_RR_TRACE=1` reports live active-slot state, current HP, target, grapple partner and the real entry backpressure (once per interval). This is observational, does not force a result.
- Neither test overrides arcade camera, credits, Golden Master, disables slot occupancy, or claims a winner. 30-entrant duplicate-art stress remains an isolated testing fixture (from CP348).

## Verification
- Clang 17 rebuilt the native private executable.
- Legacy 1,200-frame stock digest unchanged: `74c7ed06cbd31352`.
- Savage profile package regenerated; identity and full materialized throw table tests pass.
- Standalone target experiment math passes Clang ASan/UBSan.
- **No completed organic finite Royal Rumble or full visual acceptance**; draft until resolved.

## Next action
Investigate the six zero-energy active CPU participants and missing top-rope move intent, add a physical interaction that proceeds via genuine contact/rope-crossing rather than timer-driven removal. Then re-run 13-entrant to winner in one uninterrupted native match. Continue replacing Savage ROM-template-specific fallbacks with independent class-compatible animations and gameplay data.
