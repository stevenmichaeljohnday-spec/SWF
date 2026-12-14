# Super WrestleFest CP443 — complete 2012 source animation tables and native dispatcher

Date: 2026-12-14. Parent: CP442 full 38-wrestler bulk art intake, GitHub commit `0c27197e36aab7af7a649e914f63494476bfa579`.

## Engineering milestone

Ingested the *actual original* five-part WrestleFest Premium 2012 source archive, including the previously overlooked `Data/AnimationTable/WrestlerAT.sml` and each wrestler's `Data/Wrestler/NN_*/wrestlerData.sml`. Original 2012 architecture reconstructed from source metadata:

- 269 original shared source animations, with original IDs, names, ordered source sprite-ID arrays (up to 24 samples each), opposing animation references, authored x-offset, facing/opposing facing, layering and 18 nonnegative `HurtTimming` values.
- 2,669 ordered animation sample positions per wrestler; 101,422 positions across 38 independently mapped wrestlers.
- 1,093 authored source sprite IDs per wrestler, including shared alias IDs; 608 source files per sample roster member may be referenced through multiple IDs. All 38 actor sprite-ID tables map correctly to CP442 original private PNG frames.
- 187 normal in-range opposing animation references, plus four source animation records with unresolved external/special tokens 1000, 1001, 1002. Those special tokens are preserved, not forced into wrestler animation IDs.

### Honest source coverage, not just inflated inventory

**40,755 of 101,422 source sample positions point to the original `none_sprite.sst` placeholder.** Therefore only **60,667 positions** have non-placeholder original artwork, and **6,607 of 10,222 wrestler-animation combinations** have completely non-placeholder frame coverage. Not every named 2012 move is implemented for each of the 38 original wrestlers, even though all sprite IDs resolve. This distinction is mandatory in native gameplay promotion.

The **CP443 native C11 dispatcher** (`wf_source_anim_runtime.c/.h`) reads a compact source data bank, provides exact wrestler+animation+sample frame selection, actor-specific source offsets and source-facing/layer/impact metadata, rejects placeholder samples for gameplay selection, validates in-range opposing animation partners, and rejects special 1000+ token bindings. It **never maps 2012 animations to fabricated 1991 move IDs**, never assigns an FPS, does not edit the native 1991 engine, and does not silently borrow another wrestler's art.

The private `wf2012_source_animations.bin` is 1,370,280 bytes and contains all 269 animation definitions and 38×1,093 sprite bindings. File integrity is recorded in `CP443_SOURCE_STATS.json`. `wf2012_actors_source_frames.json` preserves exact source filenames, offset values, per-frame identity and placeholder flags. `CP443_38_ACTOR_COVERAGE.csv` gives all 38 actor completeness counts. The original CP442 23,339 PNG bundle remains included in the consolidated archive.

### Verification

- Clang C11 strict compilation + AddressSanitizer/UndefinedBehaviorSanitizer: **passed locally** for full original 38 actor database.
- The native C dispatcher iterated all **101,422 source sample positions**; correctly separated **60,667 non-placeholder** and **40,755 placeholder** positions, and rejected placeholder pair sources.
- Native original-source test verified 38 actor identities, tested corresponding `Bodyslam`/`Bodyslammed` actor roles, and refused external token IDs and unknown 1991 move mappings.
- LLVM IR emitted for real `wf_sa_load`, `wf_sa_sample_at`, `wf_sa_pair_at` and source-coverage functions.
- Synthetic fixture and Python public-source tests included in GitHub CI; headless Ghidra runs on **our compiled native C animation dispatcher**, not the proprietary original 2012 executable.
- Real 2012 source clip artwork reviewed visually for Randy Savage/Animal Bodyslam and Undertaker/Jake Roberts Suplex; all four source frames use exact 41% source sprites with no generative image modifications.

### Native gameplay limitations and next engineering objectives

This is *native-compiled source animation playback/selection infrastructure*, not actual 1991 in-match animation dispatch. It cannot certify damage, collisions, motion timing, paired contact geometry or victory logic in the native game. The source SML `FrameCount` and `FrameArray` represent authored sample order; the original game's runtime FPS/animation step duration must be measured before importing timing. Some source `HurtTimming` entries are authored fractional values but are **not yet assumed to represent native engine frame counts**. Original 2012 engine still requires complete GLES2 execution from CP438 before dynamic runtime verification.

Next: connect this binary to *isolated* native source-art package playback in the actual 1991 renderer (not just a gallery), validate actual move-to-animation crosswalks in bulk and test complete opponent interactions. Continue Superstars full-source animation recovery and RetroMania CODE/texture mechanics intake in parallel. Full independent gameplay still requires native sprite positioning, consistent pixel geometry, per-actor AI and combat dispatch.

Protected Golden Master, CP380 Arcade Master, and Royal Rumble are untouched. New native playable wrestler certification: **zero**. Provisional overall project progress: **70%**, unchanged until actual playable verification.
