# SWF CP451 — Superstars-first, exact Treatment D and eight-profile CAP0 factory

Date: 14 December 2026. Provisional overall project completion remains 70%. GitHub PR #37, `cp381-create-a-pro`, draft/unmerged.

## Actual progress

- Examined exact CP447 approved Hogan/André Treatment D trial sheets and original 1989 actor assets from CP444. The screenshots encode 4x integer pixel grids. All 4x blocks for all four A/B/C/D reference variants are precisely uniform. Extracted A, B, C and D RGBA at approved native geometry with no approximation or AI generation.
- Source C versus approved D: precisely **5 recoloured Hogan pixels** and **33 André pixels**; no changed transparency/silhouette pixels. Reconstructing complete A->D requires actor-specific A->C palette changes, 135 Hogan / 7 André pose-specific A->C exceptions, then those 5/33 C->D refined pixels. These are distinctions between approved screenshot variants, not all possible in-game frame transformations.
- Implemented source-only reproducible Treatment D C11 converter (`wf1989_treatment_d.[ch]`, generated recipe data): separate strict original-pose-hash mode and explicit palette-only mode for other poses. Native C output matches the approved D RGBA **byte-for-byte** for both poses. Hogan 54x106, André 56x118. The exact approved pose is protected by a FNV64 canonical input and output fingerprint; mismatches fail closed and do not write output.
- Native Clang/libpng visual comparison of source A -> D for both characters, manually inspected. Optimized and ASan/UBSan native render produced exactly the same PNG (SHA256 `fb3cccf582bf88a3fab74b3de0f963f8c8050a6572992b96ced7ccd9e1bbdcb7`). Never regenerates faces, shading or contours.
- Added eight candidate slots from CP442 original Superstars audit to the universal Wrestler Factory: 64-bit candidate performer IDs and independent 32-bit historical configurations in WWF 1989, with explicit artwork/animation/native release gates. New `wf1989_factory_import.[ch]` registers them using **actual CAP0 franchise API**. All 64 default 1991 move assignments are disabled (`0xFF`), **not** borrowed. Original 1989 private stand-pose packages only exist for #20 André and #21 Hogan; #22–27 have no original authenticated poses in the checkpoint.
- Native C-driven batch-animation intake (`wf1989_sequence_stage.py`) validates source SHA256, complete ordinal series, frame count, per-frame anchors, exact approved character canvas, actor identity and independently unmapped gameplay. It NEVER auto-crops/warps individual poses. It can stage future authenticated sequences using palette-only outputs flagged unapproved. Synthetic two-frame smoke PASS, but **no authentic complete Superstars source animation sequences** are present to batch convert now.

## Test status

- Clang 17 strict optimized C11 local PASS for Treatment D and eight-actor availability registry.
- Clang AddressSanitizer + UndefinedBehaviorSanitizer local PASS for converter, output comparison and native libpng renderer.
- LLVM IR emitted for Treatment D and actor registry.
- Python source/sequence intake tests PASS (synthetic frame test only).
- Real CAP0 franchise integration source committed and a GitHub CI workflow for compiling against the real CAP0 implementation added; **remote CI is queued** at checkpoint time, so real-framework link/registration still requires remote green confirmation. Do not claim the actual native gameplay engine was integrated.

## Authenticated source inventory: 8 actor candidates

- 20 André the Giant: original standing image 49x102; approved D 56x118, single private preview .pak, no full animations.
- 21 Hulk Hogan: original standing image 44x87; approved D 54x106, single private preview .pak, no full animations.
- 22 Randy Savage, 23 Ultimate Warrior, 24 Big Boss Man, 25 Hacksaw Jim Duggan, 26 Honky Tonk Man, 27 Ted DiBiase: candidate names/slots, but original sprites and complete animations absent in the CP447/CP444 archive. Do not call them imported playable wrestlers.
- New performer IDs are provisional reserved independent IDs, subject to eventual canonical performer de-duplication across eras.

## Remaining practical blockers and work

1. Authenticate original 1989 animations and source art for the six missing candidates and complete sequences for Hogan/André (current Basic Fun upgrade image alone does not establish recoverability). Ghidra not installed locally; no decompilation claimed.
2. Test native palette-only outputs of each animation pose against approved full-sequence visual references and curate only evidence-supported extra refinements.
3. Register complete sprite frames with the independent native actor renderer, no stock identity aliases; validate actions, movement, collision, impact and recovery with genuine in-match captures.
4. Native Golden Master and CP380 selftests, byte-stable screenshots, no changes to Royal Rumble. The original Golden Master, all CP380 masters and Royal Rumble source were not modified in CP451.

## Handover dependencies

- Current archive includes recovered 1989 source PNGs, original approved CP447 screenshot grids, exact A/B/C/D extracted private pixels, C11/Python source, SVG-free native PNG evidence, tests, LLVM IR and immutable logs.
- Original CP447 main archive (including CP444 2012 library): https://drive.google.com/file/d/1LVFwkcWtylc6zFkevVhKNwM7yyMc-ETg/view
- CP450: https://drive.google.com/file/d/1GSRNNyT6v1Jchykf28r36CyEaxL3ofJ1/view
- GitHub draft PR: https://github.com/stevenmichaeljohnday-spec/SWF/pull/37
