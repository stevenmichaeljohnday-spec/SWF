# CP392 — WrestleFest geometry and contact calibration (C11)

The 1991 Golden Master is the **visual authority**. This module is a data-only,
opt-in **pose projection and contact audit foundation**, not a sprite generator,
new wrestler, new match, or certified graphics implementation.

## Capabilities

- Stable foot-anchored projections (head/hands/hips/contact marker) into 320×240
  native scene coordinates, with integer-only depth, width and height transforms.
- Authored/billed heights can inform a *compressed* visual differential, with
  adjustable contrast (0 retains classic uniformity; 1000 approximates raw ratios).
- Stock mode forces original width/height scale at 1000; mutations rejected.
- No original wrestler is resized; none of the ROM, Golden Master, CP380 or
  Royal Rumble are touched.
- Contact-error reporting for later grapple/throw/rope alignment audits.
- Conservative bounds and overflow checks; Clang/LLVM and sanitizer tests.

## Limitations and evidence contracts

- `rendered_height_px` is **pose-specific** and supplied by an actual validated
  sprite-frame measurement. The separate existing 1991 `stock_pose0_geometry.csv`
  records **tile footprints**, not 12 measured wrestler silhouettes. Do not
  confuse these two measurements or claim the example test pose is original art.
- Test uses synthetic 105-pixel geometry only; the optional 1680mm / 2240mm
  example inputs are scenarios, **not** verified native renderers or recovered
  2012 Rey sprites.
- `contact` is one representative animation anchor; actual animation frames,
  grapple victims, hitboxes, collision and AI remain unintegrated. These require
  independently verified original sprite frames and native visual evidence.
- Ring dimensions and projected depth await a measured, annotated image-data
  calibration for the original 1991 stage before release tuning.

Compile:
`clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic geometry.c test_geometry.c -o test_geometry && ./test_geometry`

Emit LLVM IR:
`clang -std=c11 -O2 -S -emit-llvm geometry.c -o geometry.ll`
