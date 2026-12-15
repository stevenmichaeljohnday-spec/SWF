# CP448 — Universal geometry, independent move-event staging
14 December 2026. CP447 = 70% provisional baseline; no new wrestler/gameplay certification from CP448.

## Implemented
- `cp448_geometry.[ch]`: read-only, historically approved 1991 standing geometry for all 12 original wrestlers and original 1989 single-pose Hogan/André benchmarks. Sequence-level canonical scale, explicit feet/grip/interaction anchors, nearest-neighbour alpha-preserving drawing, checked coordinates.
- `cp448_move_events.[ch]`: strict, opt-in source animation/native input-domain separation, explicit impact frame, ordered reaction and recovery stages, verified source mapping + attack/victim art gates. No donor-derived native move identities are guessed.
- `test_cp448*.c`: 12-character geometry + two 1989 benchmarks, anchor consistency, clipping, source-specific gate checks, deterministic phase and coverage rejection.
- GitHub Clang optimized + ASan/UBSan + LLVM IR workflow `.github/workflows/cp448-geometry-move-events.yml`.
- Native Clang/libpng lab output drew all 14 original-source poses; output and full reproducibility kit in the Drive ZIP below. Source artwork is never committed to this repository.

## CP448 checkpoint and visual record
Google Drive: https://drive.google.com/file/d/1iUxp6HMYYeHg_OiI9fU_YshVd3cEqu6Q/view

Includes full Clang C renderer source, original artwork paths (requires CP447 source bundle), build logs, unit tests, LLVM IR and 14-actor native C pixel composition.
PPM SHA256 `fcec5fac7aadb8ef81b42c83f4241139107fce9c7ec2f38cd98717216f99bfbf`.

## Important boundaries
- This is a source-level C renderer, not a full in-match gameplay certification. No new match character has independently verified collision, move hit timing, attacker/victim contact animation and gameplay AI.
- 1989 Treatment D marker corresponds to *approved appearance*; exact selective pixel refinement/recolouring is not reconstructed in code. The two CP448 1989 draws use original art, changed geometrically only.
- WF2012 artwork is originally recovered at exactly 41% source scale; scaling is a production stage, not final historical geometry.
- No claim all 6,607 recovered 2012 actor clips are converted. RetroMania treatment remains unresolved.
- CP125 Golden Master, CP380 Arcade Master, and Royal Rumble source/behaviour untouched. No native engine files modified.
- Ghidra unavailable locally. No reverse engineering performed in this stage.
- Do not move draft PR #37 to main without real native gameplay and visual certification.

Next: connect actual source animation frame anchors and verified native attack-contact-reaction mappings to this opt-in module, extend for independent character generation, then demonstrate complete in-match pairing.
