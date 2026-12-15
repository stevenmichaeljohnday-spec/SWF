# Super WrestleFest — CP507 original-pixel RetroMania geometry staging

**15 December 2026 — deliverable: a usable, reversible native geometry converter and 846 source-indexed, full-frame reference sheets.** This is **not** the final approved RetroMania-to-WrestleFest art treatment. The conversion has no palette changes or hand-painted cleanup. All frames remain candidate artwork, not playable assets.

## Actual new capability

- Native C `swf507_transform_rgba` fixed-point/nearest-neighbour geometry converter built with Clang, LLVM IR, and sanitizer tests. It uses a padded 192×192 transparent canvas so action poses and excursions are not cropped when converted, preserving source pixel RGBA values for sampled pixels.
- 25 wrestler-group reference calibrations derived from **source counterpart frame 0** or earliest nonempty reference. Common source coordinate pivot (60,124) maps to padded output (96,160). Per-group fixed geometry, **not per-frame bounding-box normalization**, retains the original animation's internal positioning and source frame order.
- WrestleFest reference geometry is provisionally anchored to a **104-pixel visible reference height** based on the recovered 140×140 WrestleFest donor idle geometry (~105 pixels tall). This is an *evaluation baseline only*; it is not the final physical geometry or visual approval. A 90-pixel compact alternative is provided only as a comparison preview. Source palettes remain unchanged.
- 846 converted geometry-stage PNGs, **11,541 source frame references**, 25 groups. Two original source sequence lanes remain independently sequenced; nothing claims simultaneous action, authenticated roles or genuine timing. Each indexed output frame is a 192×192 RGBA reference. Original source artwork in CP505/CP506 is unmodified.
- `previews/review_01.png` through `review_05.png` show five groups each: original source reference / 90px compact / 104px arcade evaluation, all original source palette. User visual approval is still required **before calling this the standard or using in the game**.

## Files

- `src/swf507_geometry.c/.h`: reusable native integer arithmetic pixel geometry converter.
- `src/convert_reference.py`: deterministic conversion of CP506 source-order sprite sheets, preview or all.
- `assets/source_order_geometry_104px/*.png`: all 846 geometry-stage sprite sheets (reference only).
- `assets/source_order_geometry_104px/geometry_source_ordinal_manifest.json`: source keys and exact source ordinal mappings.
- `assets/proposed_geometry_manifest.json`: per-group fixed-point ratios, source pivot and evaluation geometry.
- `tests/run_ci.sh`, `tests/test_native.c`, `tests/verify_batch.py`: structural, source-frame identity and deterministic rendering acceptance.

## Commands

From an extracted CP507 folder:

```sh
bash tests/run_ci.sh
python3 src/convert_reference.py --library build/libswf507_geometry.so --sheets ../CP506/assets/all_original_sprite_sheets --output previews --mode preview
python3 src/convert_reference.py --library build/libswf507_geometry.so --sheets ../CP506/assets/all_original_sprite_sheets --output assets --mode all
python3 tests/verify_batch.py --library build/libswf507_geometry.so --original ../CP506/assets/all_original_sprite_sheets --converted assets
```

CI does not include commercial art. It builds the C converter and runs native tests and Ghidra compiled-symbol analysis. The private ZIP contains approved source-independent original pixels only as derived evaluation, no destructive editing.

## Boundaries and status

- This geometry stage is **not artistically approved**. Real WrestleFest-compatible palette/linework treatment, historical heights, partnered timing and final import remain outstanding.
- Original game footage/code/Golden Master/CP380/Royal Rumble/runtime/gameplay untouched. No playable slots, no new moves, no engine AI or match logic.
- GitHub holds tools and CI; the artwork archive lives outside the public source tree. Verify CI before claiming Ghidra completed.
- AJPW/NJPW reference libraries remain independently approved, untouched, and must be consolidated separately. Do not apply their artistic geometry treatment to RetroMania.
