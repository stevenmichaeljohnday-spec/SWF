# Super WrestleFest CP452 — WWF Superstars 1989 animation intake

Date: 14 December 2026. Base: CP451, PR #37 (`cp381-create-a-pro`), overall project estimate remains 70% provisional.

## Superstars-first delivered

1. **New native C11 timeline** `wf1989_timeline.[ch]`: unique 1989 actor config IDs 19890020–19890027; actor-specific clip IDs, source frame fingerprints, explicit source timing ticks, ordered ordinals and independent variable source-sprite dimensions/anchors. Sampled frames apply a **single immutable actor-space geometry ratio** across animation poses. Rejects missing/unverified original timing, source frame ordering errors, missing actor IDs, overflow and malformed frames. All output is source-only, and native eligibility intentionally returns false. No inferred 1991 combat move mapping or stock identities.
2. **New batch animation intake** `wf1989_animation_stage_v2.py`: can produce **partial archival previews** without claiming full animation libraries, unlike CP451's all-or-nothing staging; still fails closed for missing/double frame ordinals, wrong hashes, bad geometry, unknown Treatment D colours, unsafe output paths. Distinguishes natural original source pixel coordinates (44×87 Hogan; 49×102 André character calibration basis) from approved CP447 reference canvases (54×106; 56×118). Uses only the CP451 Clang native C palette converter for actual recolouring. Frame offsets and grips carry both original and scaled coordinates; source frame durations explicitly stored and labelled as `original_verified` versus `preview_declared_unverified`. No interpolation except nearest-neighbour integer source-scale reproduction; no per-frame auto-fit, synthetic motion or invented pose.
3. **Exact reference gate**: CP447 Hogan and André single original approved A poses each reproduced their Treatment D targets **byte-identically** using `approved_native_canvas` and CP451's strict authenticated reference hash. Cannot promote incomplete clips to full animation approval.
4. **Native visual review**: `cp452_native_pose_preview.c`, compiled by Clang 17/libpng, placed actual approved 54×106 Hogan and 56×118 André Treatment D pixel sprites on the same foot-baseline in a 320×240 staging canvas. This is **diagnostic presentation only**, not an in-ring engine gameplay or move verification. Optimized and sanitized PNG byte-identical (SHA256 `e7efd2bfaade07c11c464f9d13fcc8deb322039e1402e67919d53c1356512edd`). Output is `evidence/CP452_superstars_native_pose.png`.
5. **Actual source coverage unchanged**: eight WWF Superstars 1989 candidate registrations; only Hogan and André have source-authenticated standing artwork. Six named candidates have no recovered authentic sprites. **Zero full Superstars animation sequences** have been recovered/converted; CP452 synthetic variable-pose test is *not* real animation. Coverage JSON included.

## Additional original-source palette audit

The original CP444 1989 PNGs were checked directly against CP451 palette-only converter. André's 49×102 original source contains zero unmapped opaque colours and stages at 56×118 (unapproved palette-only pilot). It **does not** reproduce the later approved D reference: 3,273 RGBA pixels differ, including 1,525 alpha pixels. Hogan's original 44×87 source contains **nine unmapped colours**; converter refuses to guess them, and its batch stage correctly rolls back. This distinguishes existing exact CP447 A→D standing reference capability from original 1989 multi-palette bulk conversion. See CP452_SOURCE_ART_AUDIT.md.

## Verification

- Clang 17 strict C11 optimized tests PASS.
- Clang 17 ASan/UBSan on C timeline and native visual PASS.
- LLVM IR emitted for the timeline.
- Native C Tratment D full approved references **both match pixel-for-pixel**.
- Local Python source-stage authentic standing + synthetic cropped animation preview test PASS, including rollback, hashed input, original timing flag and unknown source barriers.
- Native optimized / sanitizer PNG byte-identical.
- Ghidra executable not present; no decompilation or unverified firmware asset extraction claimed. The Basic Fun ZIP contains an upgrade IMG, PhoenixSuit installer and software-upgrade PDF, **not** a confirmed indexed set of extracted sprites.

## Protected boundaries

- Golden Master CP125 archive unchanged; CP380 Arcade Master archives unchanged; Royal Rumble untouched. No protected game-engine source files edited, no main branch merge.
- All 1989 source pixels/approved visual reference files remain in private checkpoint, **not** on public GitHub. GitHub stores only production code/tests/log-free documentation and CI.
- This checkpoint does **not** certify complete animations, wrestler-specific AI, native collision, actual in-match gameplay, or new playable characters.

## Next CP453 development

- Triage Basic Fun firmware as a protected source library (only where supported by authenticated payloads), and recover or identify actual 1989 per-actor frame sequences; ideally use Ghidra when relevant binaries are found.
- Ingest one complete, source-authenticated 1989 clip through the new pipeline with original timing and pose anchors. Review a family of poses before approving exact D refinements beyond the two standing templates.
- Bind verified 1989 animation metadata and real rendered sprites to independent CAP0 engine slots and run genuine native match certification, without touching the protected modes.
