# CP478 — Universal animation-frame catalog, fail-closed RetroMania bridge

Date: 2026-12-14. Baseline remains **76%**. Built on confirmed CP477 GameMaker YYTEX importer and existing CP476 source geometry.

## Implemented
- `swf478_catalog.[ch]`: supports all four source families as independent IDs; frame-varying dimensions; different per-frame durations; immutable source atlas crops; approved-wrestler profile transforms for grips, feet, impacts and collision rectangles.
- Validates atlas dimensions and a pinned decoded RGBA fingerprint (FNV64). The fingerprint is an **accidental mismatch check**, not cryptographic source authentication. Independently verify original file SHA256 against user-provided metadata.
- Bounded frames/ticks, strict consecutive source frame ordinals and fail-without-altering-output behavior.
- Links exact actor/animation/native-event IDs and clip duration into **the existing** `tools/multisource/cp448_move_events` native move bridge. No speculative stock move fallback; no parallel move-state schema.
- Two-level approval requirements: source timing/crop/landmark and provenance/crosswalk flags; **setting these flags is not evidence of native gameplay certification**.
- Synthetic tests cover all four source families, source-pixel crops, independent durations, geometry, tampered pin, invalid crop, overflow, and explicit verification gate. GitHub CI compiles with the actual original CP448 source.
- Real donor verification in local package only: `uwc_ring_0.yytex` (512x512; FNV64 88eed239e3fbb8e9) and `always_sunny_0.yytex` (512x256; FNV64 d696132130d239c5) decoded and losslessly sampled by CP478. Both are authentic **arena** textures, not certified wrestling frames. Original source textures are NOT in GitHub.

## Outstanding
- RetroMania full GameMaker resource database / `data.win` (or equivalent), exact wrestler texture pages, animation ordinal maps, cadences, foot landmarks and kickout/reversal runtime logic not yet recovered.
- No RetroMania artistic treatment approved; no character artwork conversions or match integration; no new gameplay verification, no CP380/CP125/Rumble modifications.
- Ghidra CI checks our compiled **native catalog**, NOT original RetroMania executable.

Local verification: Clang 17 strict C11 optimized + ASan/UBSan PASS; LLVM IR generated; two genuine YYTEX page intakes PASS with their expected FNV hashes. Synthetic per-frame flags cannot certify genuine source animation provenance.

GitHub CI compile (without donor files): use `clang` linking `create-a-pro/cp478/swf478_catalog.c`, `create-a-pro/cp477/swf477_yytex.c`, `create-a-pro/cp476/swf476_geometry.c`, `tools/multisource/cp448_move_events.c`, and `create-a-pro/cp478/tests/test_swf478_catalog.c` with `-lbz2` and include directories for each.
