# Super WrestleFest CP444 — Native mixed-source rendering checkpoint

Baseline: CP443, commit 90e1baa5e7af99c857bfc8018fe486f44c81fb71. Development branch: cp381-create-a-pro; PR #37.

## What is working

The same Clang-built C/libpng compositor decodes and draws art from the original WrestleFest 2012 library (38 wrestlers, 23,339 41%-scaled sprites; selected via 269 original source animation records) AND original WWF Superstars 1989 (Hulk Hogan and André genuine single-pose 100%-resolution RGBA artwork). In an isolated copy of the real CP380 native 1991 engine, an explicit four-slot lab adapter can suppress the stock body ONLY after validating the donor PNG, actor, frame and clipped visible-alpha content. The game uses the existing native simulation; no move ID/timing mappings are invented.

**Real mixed native match visual:** native_mixed_2012_1989_600.png = source-era Savage and Jake on left (2012) and Hogan and André on right (1989), frame 600 of the intact 1991 game renderer. Source images not AI-generated or retouched; viewport geometry is preliminary and screen depth is NOT gameplay certified. The before photo is native_baseline_600.png.

38 real-source actor checks, 10 original-table cross-actor pair draws, 38 placeholder veto checks, two original 1989 single-pose source art checks all passed. Synthetic native-preview tests include front-end/rumble disallow, four slots, source scale gate, frame rejection, alpha clipping, and fallback. The engine's 1,200-frame digest remained `74c7ed06cbd31352`.

## Files

- `predecessor/SWF_CP443_Original_2012_Animation_Factory.zip`: retains the entire CP443/CP442 private original-source bundle (the 23,339 PNGs, source indices, 1989 originals and native source animation database). No need to repack 23,339 images twice.
- `native/CP444_Clang_wfengine_lab_linux_x86_64`: actual scratch-built engine executable (requires CP380 original engine runtime paks). This is NOT a self-contained user-installable game.
- `source/tools/multisource/`: source neutral C compositor, real native four-slot preview adapter, synthetic tests, Ghidra script, scratch-only attachment script, docs, stats. These source-only files are committed to GitHub.
- `metadata/wf2012_source_animations.bin`, `metadata/cp444_1989_original_art.json`, `metadata/CP444_SOURCE_STATS.json`: original-source runtime library and verified cross-game identity/size keys.
- `private/1989/`: source original portraits for two actor tests, copied without modifying pixels. The complete 2012 41% frame ZIP is preserved in the CP443 predecessor archive.
- `evidence/`: original, four-source 2012, and mixed-source native comparison screenshots, Clang build/test logs, LLVM IR, exact framebuffer SHA256 hashes.

## Reproduction boundaries

Unpack the 2012 frames from CP443's predecessor ZIP to a PRIVATE directory and make the metadata `wf2012_source_animations.bin` accessible. CP444's optional scratch patcher only accepts `/mnt/data/CP444_scratch` after an explicit marker and refuses original source directories. The original Golden Master, six CP380 archive parts and `src/rumble.c` were never edited. `WF2012_LAB_ENABLE`, `WF2012_NATIVE_BULK_PREVIEW`, `WF2012_NATIVE_BULK_REPLACE` all require `1`; source actors/animations are explicit. For 1989 poses, original dimensions and `WF_NATIVE_SOURCE_SCALE=100` must be provided. Any missing/transparent/placeholder source pose leaves stock rendering intact.

RetroMania remains an active separate source (403 state symbols identified in CP419). Its complete original data.win/yytex art and source timing are not newly analyzed in CP444; the generic raw-source compositor is ready for verified individually cut source frames but must not claim RetroMania integration yet.

## Next high-value work

Batch-select independent native wrestler IDs and actor profiles rather than presenting as borrowed stock object bodies; connect original 2012 action families to independently measured native move events and collision/feet anchors; recover full 1989 actor animations; obtain and decode original RetroMania texture/body animation data, then integrate broader mechanic families with verified source semantics. Continue native rendering and input/collision tests with mandatory visual signoff.

No additional complete playable wrestler is certified by CP444. Provisional overall completion remains 70%; test-backed presentation progress only.
