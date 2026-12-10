# CP358 — WarGames experimental crowd solver
Authoritative baseline: CP357 consolidated Linux native engine. CP358 archive contains the full native source, compiled engine, asset data, testing tools and rendered evidence.

The new solver lives in src/wg_spread.c/.h. The validated legacy CP354 separation system **remains the default**. The new system activates only when WF_WG_SPREAD=1 and WarGames is active.

It uses an objective comprising foot-overlap and the composite footprint of a linked ROM grapple; each free wrestler can move up to 6 pixels/frame via strict-improvement candidate search. It never moves an animation-locked body, does not teleport, and respects the physical ring boundaries. Environment variable WF_WG_SPACE_TRACE=1 enables the diagnostic WG_SPREAD score. Native make test fixture wg358test uses LLVM Clang ASan and UBSan.

## Verified 10 December 2026
- Full LLVM/Clang build and protected Golden Master 1200-frame regression PASS; unchanged digest 74c7ed06cbd31352.
- CP351 through CP357 targeted tests PASS, plus CP358 deterministic spacing and paired-grapple protection PASS.
- CP357 no-spread default replay: team 1 Dangerous Alliance wins frame 7320, 10 entrants, genuine native winner display.
- CP357 no-spread smart camera replay: team 0 Sting's Squadron wins frame 1705, 10 entrants, genuine native winner display.
- With experimental spacing AND smart camera (seed 4), no winner through 16000 frames; unacceptable for promotion to default. Native screenshot shows ongoing gameplay, not victory. Logged, not hidden.
- In logged experimental samples congestion was often reduced to zero for that frame, but this is a spatial metric and NOT sufficient to claim improved match experience.
- Human match victories/defeats, crowd presentation, camera artistic acceptance and game exit remain outstanding.

Native engine integration: add #include "wg_spread.h" to wg_live.c; in WarGames-only late-frame separation block (after native motion), choose wg_spread_resolve() when WF_WG_SPREAD=1, otherwise keep wg_space_resolve(). Write back only free actors, reproject their screen feet with same pose offsets. Include wg_spread.c with wg_live.c when building isolated bridge tests. Complete integrated source and Makefile is in the checkpoint archive.

To reproduce default outcomes and exposed experiment: python3 tools/cp358_match_gate.py (captures native match and raw logs). No fake winner or synthetic frame acceptance is used.

Status: EXPERIMENTAL, NOT GAMEPLAY-ACCEPTED. Do not merge as approved default until realistic 10-entrant match finishes, camera and visual evidence pass.
