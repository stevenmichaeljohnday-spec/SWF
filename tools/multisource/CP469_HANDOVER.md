# CP469 — Native calibrated source-pair compositor
14 December 2026. Parent CP468, development PR #37; project baseline remains **76%**.

## Native production engineering
- Connected the CP468 per-wrestler stature profile to CP466 verified actor-source identities and the CP444 existing real PNG compositor. CP469 operates **after** the approved 41% artwork conversion: target 97 px / measured 99 px for provisional Savage and 105 px / measured 99 px for approved Big Boss Man, as examples only. Neither the original 2012 source frame nor the existing 1991 game art is reauthored.
- Added opt-in, nearest-neighbour scaled drawing into the original compositor's single libpng decode/alpha-cache translation unit via `cp469_compositor_extension.inc`. Its public `wf_sc_scaled_probe`/`wf_sc_scaled_draw` calls preserve source frame key, flip, original 41% source offsets, drawing order, transparency and independent uniform x/y rational stature corrections.
- `swf469_render_calibrated_pair` validates **both** original source actors through CP466 canonical identity and original source-archive SHA256 evidence, then **recalculates** both CP468 profiles to reject modified targets (even if forged review flags are present), preflights both real PNGs and draws in a scratch framebuffer. Atomic commit only if both pass, with caller output unchanged on rejection.
- Provisional wrestler stature stays explicitly marked provisional; stage does not independently certify contact point locations, physical hitboxes, animation cadence, collision, damage, native move mapping or in-match visual production readiness. No original Royal Rumble or stock combat modifications.
- Existing CP444 `wf_sc_probe` and `wf_sc_draw` interfaces remain source-compatible. Legacy CP467 renderer CI regression runs against the newly extended compositor.

## Verification
- Local strict Clang17 optimized C11, ASan/UBSan and LLVM IR PASS using temporary local source-animation/PNG mocks for unavailable full original source bank, **not** a claim of local original native game playback.
- GitHub CP469 CI must compile the actual CP443 source animation runtime, original CP444 libpng compositor and existing CP448 approved geometry source. It produces a copyright-free synthetic PNG and checks the calibrated pair + independent legacy CP467 renderer before remote PASS is claimed.
- Ghidra 12.2 headless must analyse the compiled actual native modules, not proprietary ROM or commercial 2012 executable.
- No authenticated WrestleFest 2012 original paired full-source-bank animation test or native 1991 live match screenshot is claimed; those assets and actual source move timing are the next essential inputs.

## Protected baseline
CP125 Golden Master, CP380 Arcade Master, Royal Rumble and original original-game geometry benchmarks unchanged. No playable wrestler newly certified. Progress estimate stays 76%.
