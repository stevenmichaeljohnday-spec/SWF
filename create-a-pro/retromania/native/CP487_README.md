# CP487 — RetroMania native paired-pose source evidence
Date: 15 December 2026. Based on CP486 source-pair research.

**Implemented:** C11 `swfrm_pair_diagnostic_frame` joins the existing CP486 authenticated-source ordinal pair guard, CP483 approved wrestler geometry, CP484 original RGBA two-actor renderer and CP485 true source-pixel silhouette measurement. A single transactional call reconstructs an authentic source pair, computes on-screen alpha occupancy, and atomically renders the original source pair into a 320×240 canvas. Invalid original frame, actor identity, geometry, source PNG or viewport bounds leave the caller's output and diagnostics untouched.

**Verified locally:** Strict Clang optimized; ASan/UBSan; emitted LLVM IR; source-neutral PNG regression and 6 deliberately invalid original-art requests. For two actual source pair candidates (Smash Bear Hug vs Animal and Hawk receiving Bear Hug, 9 original frames each), 18/18 resulting full native RGBA buffers match independently verified CP486 reference frames exactly. Original source frame/geometry data is preserved; a 2×9 chronological spatial ledger records independent opaque areas, bounds, stage-relative overlap and frame-to-frame changes.

At **illustrative diagnostic stage positions only**, visible pixel overlap in the original frames ranges from 161–847 (Animal) and 138–888 (Hawk) pixels. This is *not original game positioning or verified physical move contact*. The API always reports gameplay authorization=false and overlap_is_hit=false. Timing, paired animation ownership, actual hit/collision geometry, move dispatch and artistic conversion remain unverified.

**Private checkpoint:** `SWF_CP487_RetroMania_Native_Paired_Pose_Spatial_Evidence.zip`, 80 entries, SHA-256 `c105da22a0fef635062763981da34d7bda79ffef8af25c1e57c9f8b4215ced07`, with 5 authentic original texture PNGs, 3 source frame indexes, 18 original CP486 reference RGBA buffers, C source, tests, actual frame proofs and CSV. Clean extracted replay and per-file SHA256 checks PASS. Commercial assets excluded from GitHub.

**Ghidra:** a pinned Ghidra 12.2 Actions postscript checks actual Clang-built SWF native functions, not the original RetroMania vendor executable. Remote run result must be checked separately; local tests are already green.

**Protected:** original Golden Master, CP380 Arcade Master and Royal Rumble unmodified. The other 20 provisional historical wrestler geometry profiles remain untouched. Native real gameplay integration is not approved.
