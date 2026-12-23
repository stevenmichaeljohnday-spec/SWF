# CP451 — WWF Superstars 1989 Treatment D recovered and independent roster intake

14 Dec 2026; CP450 baseline, overall project estimate still **70%**. This is a sprite-conversion and roster-registration engineering increment, **not** an eight-wrestler native gameplay integration.

## What was actually recovered

CP447's two approved pixel-perfect palette trial sheets are **4x nearest-neighbour arrays**, not just illustrative images. `recover_reference.py` extracts the original reviewed A, C and D 1x pixels without interpolation. Their 4x blocks are perfectly uniform and **C vs D modifies exactly five Hogan pixels and 33 André pixels**; alpha silhouettes are unchanged.

`generate_treatment_d.py` derives actor-specific reproducible colour maps **A -> C**, plus a whitelist of remaining pose-only corrections, then the verified 5/33 **C -> D** final edits. The SHA/FNV fingerprints are strict gates: `WF1989_REFERENCE_EXACT` refuses non-identical input, wrong dimensions and unexpected pixel palettes; a successful native C conversion must hash to the exact approved Treatment D pixel array. `WF1989_PALETTE_ONLY` can process further authenticated frames, but explicitly omits pose-specific corrections and marks these output frames *not artistically approved*. No inferred art, invented pixel edits or full-sequence approval.

**Native screenshot:** `evidence/CP451_Treatment_D_native_comparison.png`, produced with Clang C + libpng from original reviewed A RGBA, compares both actors before/after D. Byte exact against original screenshot-derived D (different from matching screen text, which is excluded). All RGBA and pixel references are retained only in private ZIP, never committed to GitHub.

## Independent candidate roster

8 named candidates from CP442 source inventory are assigned independent 64-bit permanent actor keys, 32-bit historical configuration IDs and 1989 private package slot numbers (20–27). No stock identity reuse. Actual authentic source standing frames and private preview .pak are verified **only** for André (#20) and Hogan (#21). The other six (Savage, Warrior, Boss Man, Duggan, Honky Tonk Man, DiBiase) have no authenticated source frames in the CP447 archive. All eight currently have incomplete source animation sequences and are **not** native-gameplay certified. Gaps are recorded, not filled with approximations.

## Sequence factory

`wf1989_sequence_stage.py` is a source-safe **batch intake** driven by an authenticated JSON frame manifest. It requires fixed approved actor-space canvas across all frames, original frame ordering and exact file SHA-256, explicit anchor coordinates, complete source declaration, and Clang-compiled native C palette conversion. It creates entirely new output files without altering source originals, and stamps output `D_palette_only_unapproved_pose` with `native_gameplay_certified=false`. It rejects incomplete source animation groups, missing/duplicate ordinals, unknown colours, incorrect geometry, and existing output paths. It does not infer or manufacture animation timestamps, moves or collision identities. Sequence alignment and stage release remain gated.

## Verification

- Clang17 strict C11 optimized: PASS.
- Clang17 ASan+UBSan: PASS, all source reference and synthetic test paths.
- LLVM intermediate representation: generated.
- Native C Treatment D exact output: Hogan 54×106, 5 final pixel edits; André 56×118, 33 final pixel edits; all source alpha shapes unchanged.
- Native C libpng 4x screenshot visually inspected.
- Factory sequence pipeline: synthetic 2-frame smoke PASS, failure gates PASS. This fixture does **not** constitute real 1989 animation recovery.
- GitHub CI workflow added; remote result must be verified independently.

## Remaining blocker

The Basic Fun uploaded firmware is an `IMAGEWTY` upgrade image with embedded Android boot data, not yet authenticated sprite sequences or a source-extracted Superstars ROM. Ghidra executable is not installed in this environment. Do not state that the remaining six fighters or complete animations are recovered until actual source verified. Ghidra-compatible review may be added when the relevant executable/ROM is identified.

## Next

1. Locate authenticated 1989 original animation poses for the six missing candidates and full Hogan/André clips from the authorized original sources, with hashes and frame order.
2. Apply per-actor Treatment D palette pilot to imported sequence sets; review different pose families before authorizing selective pixel edits.
3. Connect 1989 clip inventories to independent runtime actor bindings (without aliasing stock wrestler IDs) and verify source timings, grips, impact, recovery and renderer frames.
4. Mandatory native match screenshots and protected baseline tests before releasing gameplay. **Do not change Golden Master, CP380 Arcade Master or Royal Rumble.**
