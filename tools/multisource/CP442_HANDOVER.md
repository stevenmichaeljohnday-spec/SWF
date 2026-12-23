# Super WrestleFest CP442 — wholesale cross-game intake

**Checkpoint:** CP442, 2026-12-14  
**GitHub:** PR #37, `cp381-create-a-pro`  
**Status:** Complete source-art bulk intake and reproducible native validation; no newly certified playable characters.

## Main deliverable

- `private/CP442_2012_41percent_all_38.zip` — **23,339 41%-size RGBA PNG frames**, from all 38 independently recovered 2012 wrestler archives. Verified ZIP CRC and per-original-actor comparison for 38 idle sprites.
- `metadata/wf2012_frame_index.json` — 23,339 original SST filename, parent-archive, source SHA256, scale and private PNG asset references.
- `metadata/wf2012_sequence_groups.json` — 6,796 candidate animation-name groups, segregated by wrestler.
- `metadata/wf1989_bulk_actors.json` and `private/1989/` — 8 source-reviewed actor identities, **2 verified source poses/native art packages** (Hogan, André), other 6 not claimed.
- `metadata/retro_reviewed_symbols.json` — 11 exactly evidenced RetroMania GameMaker names from CP419; importer can independently process the entire `data.win` STRG if original file is supplied.
- `metadata/wf_bulk_stage.tsv` — 23,358 records validated by native Clang factory acceptance gate (23,339 + 8 + 11).
- `private/CP442_38_wrestler_source_review.png` — non-generative 38-actor original 2012 sprites at 41% for visual inspection.
- `tools/multisource/` — runnable Python and C source tools, tests, Ghidra verification script, full engineering document.
- `evidence/` — local LLVM and batch/asset CRC evidence.

## Important boundaries

The source artwork and public source code are separated. No original source sprite, commercial ROM or proprietary executable is committed to GitHub. **Actual native match animation, full wrestler-specific gameplay, mechanics, timing, collision and AI remain to be integrated and visually verified.** Source classification is not a native move crosswalk. Golden Master, six CP380 Arcade Master archives, and Royal Rumble are untouched.

## Available private source archives (already in connected Drive)

Five extracted original 2012 app ZIP parts in the `WrestleFest 1.07 Extracted` folder, and `SWF_CP436_Hogan_Authentic_DualPalette_Native_Checkpoint.zip` in the SWF processing folder. RetroMania GameMaker runtime state names are from the previously verified CP419 checkpoint; the full RetroMania data.win source was not locally available for this pass.

## Follow-on

Use the full private ZIP to feed actual per-wrestler native package generation in bulk, validate event/timing/sprite roles against source, and visually verify real native gameplay. In parallel, recover missing six Superstars animation sequences and load the entire original RetroMania source into the name/state/asset intake pipeline. Preserve this checkpoint as a fallback.
