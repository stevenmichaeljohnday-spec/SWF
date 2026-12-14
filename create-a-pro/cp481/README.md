# Super WrestleFest CP481 — RetroMania real-source sprite/frame recovery

**Date:** 14 December 2026. **Input:** original RetroMania 2025.09.12 `data.win` (73,641,532 bytes, SHA256 `f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10`). **Revised source discovery:** `RetroMania_Part_006.zip` in the existing processing folder. Original wrestler texture pages recovered from `RetroMania_Part_007.zip` and `RetroMania_Part_008.zip`, not from the first 212-entry game folder listing. Source files are user-provided and kept out of the public GitHub repository.

## Verified native recovery

- 18,893 actual `SPRT` records, 145,477 actual `TPAG` page rectangles, 145,457 sprite frame references.
- 107 `TXTR` texture pages; 66 `TGIN` groups (65 groups represented in mapped frames).
- Native C11 importer handles GameMaker sprite names (`STRG`), frame ordinals, integer source crop rectangles and canvas/offset, and links texture ID to named group via `TGIN`; bounds/absolute pointers checked. All 145,457 frame references resolve to `TPAG` records; 20 texture-page rectangles are unreferenced by sprites.
- Source groups: Macho Man 626 sprite sequences / 5,041 frames; Ax 639/5,189; Smash 640/5,197; Hawk 634/5,006; Animal 634/4,989. Combined 3,173 / 25,356. *These are sprite sequences, not independently playable moves.*
- Full crosswalk at `evidence/retromania_all_frames.csv`; relevant subsets at `evidence/retromania_focus_wrestler_frames.csv`; sprite directory and semantic family audit also included.
- Exact original external YYTEX textures for Macho Man, Hawk, Smash recovered and decoded with existing SWF CP477 C decoder. Verified contact sheets in `previews/`; their composed checkerboards are merely display backgrounds. Image pixels and frame order are from the original source; no retouching, generative images or inferred poses.
- The donor's `move_properties.json` exposes 27 profile rows and 2,671 numeric move-category records across them (including five repeated Robert Gibson-labelled profiles). Source values are indexed in `evidence/retromania_move_properties_reference.csv`, not installed as native gameplay balance.
- Tested locally: strict Clang 17 optimized and ASan+UBSan; full actual data.win pass; modern synthetic source fixture and broken frame-pointer rejection; LLVM IR generated.

## Dataset use

The recovered `source_x,source_y,source_w,source_h` gives a crop rectangle **within the source texture**. The fields `offset_x,offset_y,canvas_w,canvas_h` reconstruct the game's unscaled sprite canvas and avoid drift between frames. `texture_id` identifies a TXTR record; `group_name` identifies the associated external YYTEX group. Use the real PNG pixels to establish a reference, not assumed timing. Frame ordinals do not encode per-frame durations or legal native move events. Animation family labels in the index are lexical suggestions for review, not authoritative gameplay triggers. Sprite group names do not authorize independent wrestler identity or combat state.

Native engine integration follows the source-neutral CP478 catalog and CP448 combat hooks; this checkpoint delivers actual source geometry / sequences and a stable C import layer, **not** a gameplay switch-over or wrestler acceptance. RetroMania art conversion remains to be approved, separately from the WrestleFest 2012 Savage 41% source scaling and Superstars Treatment D.

## Build / test

`bash run_tests.sh` on a system with Clang, Python and original `data.win` optionally mounted in `/mnt/data/retromania_recovered/data.win` (fixture tests work without it). The executable is `evidence/swf481_probe`. Example: `./evidence/swf481_probe /path/to/data.win spr_MachoMKickOutOfPin`.

GitHub Actions CI runs clean Clang / LLVM / ASan+UBSan with an entirely synthetic fixture. Ghidra headless verifies compiled native importer symbols; donor executable is not published. Check the run results before marking remote CI complete.

## Protected scope

CP125 Golden Master, CP380 Arcade Master, Royal Rumble, approved roster geometry and other artistic standards remain untouched. GitHub branch `cp381-create-a-pro` / draft PR #37 remains unmerged. Overall 76% project completion carried forward rather than recalculated from reference extraction.
