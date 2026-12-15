# CP482 — four-library source intake completed (14 Dec 2026)

The user directed a single extraction/indexing pass across donor sprite artwork, moves and arenas, with Universe Mode resources indexed for later development. CP482 performs that pass on the **complete** RetroMania archives, while preserving original donor provenance, source pixels, names, source frame ordinal and source canvas.

- Wrestler Factory: 25 original wrestler groups, 15,944 source sprite definitions, 128,439 source-frame references; original atlas texture files all recovered and indexed. 25 pixel-exact original idle poses rendered and measured.
- Move Factory: 403 named wrestler state-script resources, 99 distinct move-property category keys, 2,671 move profile rows, all 15,944 character animation sequences catalogued as candidates; none of these are yet certified SWF native moves.
- Arena Library: 27 arena/environment groups, 46 game room records, 340 game object names. Original atlas previews show source art only; no scene recreation or collision acceptance.
- Universe Archive: nine presentation groups indexed, detailed asset acquisition deferred.
- Native factory: actual-source alpha-correct canvas reconstruction, deterministic nearest-neighbour preview transform and measurements; build and sanitizer tests successful, LLVM source generated. Full source atlas bounds checks passed for 141,192 externally mapped frames.
- Current limitations: RetroMania conversion treatment not approved; explicit script-to-animation-to-combat crosswalk, synchronized opponent poses and playback timing not yet certified; assembled arena geometry not exported; source is research/development and third-party rights must be resolved prior to redistributable public builds.
- Source code and automation pushed to `stevenmichaeljohnday-spec/SWF` draft PR #37 on `cp381-create-a-pro`, and the consolidated ZIP mirrored to Google Drive. Validate the resulting CI run before declaring remote Ghidra pass.
- No changes to CP125 Golden Master, CP380 Arcade Master, Royal Rumble or approved geometry. Completion percentage unchanged at 76%.

## Self-contained recovery
The private CP482 ZIP includes `private/data.win`, all 98 original `private/*.yytex` files, original `move_properties.json`, and the user-provided `RetroMania_manifest.json`. Re-run `bash run_tests.sh` and Python extractors from the unpacked CP482 directory without re-downloading the original eleven parts; the C code and metadata only (no commercial game bytes) are in GitHub.

## Authoritative CP482 recovery locations
- GitHub development branch: https://github.com/stevenmichaeljohnday-spec/SWF/tree/cp381-create-a-pro/create-a-pro/cp482
- Full private source-master segments and SHA manifest: see `README.md`, durable Google Drive IDs included. Master SHA256 `b0c39b917931c23f44e253934d08bd1033d028d1012645680fcf00398d162f04`.
- Compiled native conversion has completed Clang/LLVM + Ghidra verification. Restore utility is a pure Python offline verifier and regression-tested on synthetic splits.
- User-approved protected baselines remain unchanged. The source master is one CP482 checkpoint, split into four transfer parts for Google Drive.
