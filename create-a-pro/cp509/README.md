# SWF CP509 — authenticated RetroMania original sprite authored-rate library

**Development date:** 15 December 2026. **Branch:** `cp381-create-a-pro`, PR #37.

## Materially new deliverable

This checkpoint **joins original sprite playback metadata recovered in CP488** (the complete 18,893 original GameMaker SPRT sprite speed values and types, authenticated against the user-supplied source) to **all 846 CP502 source-name animation candidate pairs** and **all 846 CP508 approved physical-geometry animation sheets**. 1,692 original source sprites are mapped with their source ID/name, source frame count, exact original authored speed, source speed unit (frames per second or frames per game step), and per-original source-ordinal default-rate frame indices at 17 game ticks. The original source game rate is 60 steps per second (CP488 GEN8 verification). Original source art, palettes, physically approved proportions and frame order are untouched.

**Important limits:** source-name candidate lanes are *not* verified real wrestler roles, nor verified cross-wrestler animation pairs. Source-authored speed is not necessarily effective in-game `image_speed`: original scripts can override it. Some clips have different default rates; playback may pause, loop, hold, terminate or switch independently. `OUT_OF_SOURCE_RANGE` is explicit, not secretly clamped or looped. **Do not infer runtime timing or synchronisation** from source sprite defaults. This is a complete and useful donor-library source-rate index, not the final original game's timing engine.

## Actual verification

- Input rows: **18,893** source-authored sprite rate rows, **846** candidate rows, **846** approved geometry manifests.
- Output: **1,692/1,692** source-named clips joined, zero missing IDs, zero mismatched names/frame counts/geometry lane ordinals.
- **1,056** clips encoded in source as `frames_per_game_frame`; **636** as `frames_per_second`.
- **121** candidate pairs have different source-authored lane default rates. This is evidence *against* any assumption that a pair advances with identical timing.
- Native Clang/LLVM strict build, ASan/UBSan, malformed-input rejection and synthetic defaults.
- **28,764** independently reconstructed default tick lookups agree with the native C sampler. Out-of-source-range tick sampling is explicitly reported, never interpolated.
- Six visual example rows from the exact approved CP508 source pixel sheets show source-default independent lane advancement, **not** certified effective in-game playback.
- Ghidra GitHub CI only verifies compilation and discovery of `swf509_sample_default`, not commercial GameMaker bytecode semantics. Ghidra *pass* status requires completed remote CI log.

## Files and use

- `outputs/original_source_authored_rate_1692_clips.csv` — **Wrestler Factory/Universal Move Library source-rate metadata**.
- `outputs/original_source_default_tick_trace_1692_clips.csv` — default-source-rate trace at ticks 0,1,2,3,4,5,6,7,8,9,10,12,15,20,30,45,59 (60 steps/sec); ranges are explicit.
- `outputs/default_rate_asymmetry_NOT_sync_proof.csv` — 121 authentic source-rate differences.
- `outputs/authored_timing_join_report.json` — source provenance and evidence limits.
- `src/swf509_authored_rate.[ch]` — independently reusable defensive native source-default ordinal sampler.
- `src/build_authored_timing_library.py` — reproducible three-input join and re-verification.
- `tests/*` — Clang, LLVM, ASan, UBSan, independent Python/native trace and synthetic contract tests.
- `previews/CP509_Original_Source_Authored_Default_Rate_Samples.png` — original approved artwork, nearest-neighbor paste/crops only.
- `metadata/` — private immutable source-derived CP488, CP502 and CP508 inputs needed to reproduce joins; original game binary/artwork is not redistributed here. Do not commit private metadata to GitHub.

From extracted CP509 directory:
```
bash tests/run_ci.sh
python3 tests/test_synthetic_contract.py
python3 src/build_authored_timing_library.py --rates metadata/CP488_all_18893_original_sprite_speeds.csv --pairs metadata/CP502_role_counterpart_candidates.csv --geometry metadata/CP508_approved_geometry_source_order_manifest.json --out outputs
clang -std=c11 -O2 -shared -fPIC src/swf509_authored_rate.c -lm -o build/libswf509_rate.so
python3 tests/verify_real_source_join.py --lib build/libswf509_rate.so --index outputs/original_source_authored_rate_1692_clips.csv --traces outputs/original_source_default_tick_trace_1692_clips.csv
```

## Hand-off to CP510 (RETROMANIA donor-library closure)

No more geometry, extraction, move-specific optimisation, synthetic pair claims, or game engine modifications. Consolidate the original and converted sprite libraries, source-rated metadata, animations and arena source assets already recovered into **Wrestler Factory / Universal Move Library reference directories** with a structured source-authentication status for each field. Use original timing only in future engine work after genuine role/clock validation. The donor library can be archived with explicit unknowns. Do not block reference-asset closure or fabricate runtime move data in order to declare victory.

**No playable slots, no live sprite patching, no Royal Rumble/Golden Master/CP380 modifications.** CP509 is a donor-library reference capability, not a game engine completion milestone or an invented overall %.
