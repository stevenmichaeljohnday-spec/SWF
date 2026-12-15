# Super WrestleFest — RetroMania approved physical geometry propagation (CP508)

Date: 15 December 2026. Scope: source reference library only. Geometry of **25/25 wrestler standing sprites was visually approved** by the user before this propagation. Historical billed heights/weights remain provisional, but the **visual dimensions and physique proportions are LOCKED**. Do not repeat an approval loop or change proportions.

## New deliverable

Using CP506 original-pixel source sheets and the previously approved 25-row bespoke geometry matrix, a native Clang-built **independent X/Y fixed-point nearest-neighbour converter** applies consistent *per-wrestler* physical dimensions across all animations without per-frame auto-normalisation. Actual completed batch: 846 source-indexed animation-sheet PNGs, 11,541 frame tiles, 25 actor groups, 0 source-hash mismatches, 0 transformed frames touching output canvas edges. The source lanes preserve original ordinal order. Existing CP507 used a uniform target height and is superseded *for geometry*, but should not be deleted.

`assets/approved_standing_sprites/` contains the 25 approved reference PNGs unchanged. `assets/approved_25_geometry.csv` contains the original individual proportions plus a visual approval status column updated to the user's explicit approval; `assets/approval_source_provisional.csv` retains the exact before-approval input dataset. The previously approved standing artwork is not regenerated, altered or overwritten.

`assets/approved_physical_geometry_source_order/` contains the propagated PNGs and original lane/ordinal manifest. Output tile size is 224×224, eight tiles per row. Original CP506 source pixels are immutable; native nearest-neighbour remaps source RGBA without recolouring or smoothing, using shared source pivot (60,124) and output pivot (112,180). X and Y scales derive independently from each actor's approved (target_width/source_width) and (target_height/source_height) ratios.

## Rebuild and verify

1. `bash tests/run_ci.sh` — native Clang strict C11, LLVM IR, debug binary and address/UB sanitizer.
2. `python3 tests/test_profile_synthetic.py` — all 25 approved calibration ratios tested against native source/pixel positions; no proprietary artwork needed.
3. `python3 src/apply_approved_geometry.py --source ../CP506/assets/all_original_sprite_sheets --geometry assets/approved_25_geometry.csv --library build/libswf508_geometry.so --output assets/approved_physical_geometry_source_order` — exact-source transformation; requires Pillow and the original CP506 source sheets.
4. `python3 tests/verify_batch.py --root assets --original ../CP506/assets/all_original_sprite_sheets` — validates all output sheets, actor groups, frame counts and source/converted sampled cells.
5. GitHub Actions workflow `cp508-native-geometry-ci.yml` independently invokes Ghidra 12.2 against the compiled symbol `swf508_transform_rgba`. CI excludes commercial sprite artwork; local private archive includes original approved references and all new converted sheets.

## Explicit remaining limitations

The 846 clips came from previously identified **source-name candidate pairings**. Their actual wrestler roles, authentic runtime frame intervals and paired motion synchronisation **remain unverified**. An unchanged source frame order is not equivalent to a verified paired animation. The approved 25 standing physical shapes are locked; the new batch is a derived reference library, **not approved gameplay animation timing**.

No changes to Golden Master, Arcade Master, Royal Rumble, gameplay engine, playable slots, live scene assets, or existing donor libraries. Not a RetroMania standalone recreation. This archive must be folded into a legitimate main consolidated checkpoint, not treated as an arbitrary percentage increase or an excuse to open additional unrelated analysis workstreams.
