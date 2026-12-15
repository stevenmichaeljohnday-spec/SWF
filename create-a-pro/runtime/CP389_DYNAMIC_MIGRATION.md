# CP389 — Dynamic Wrestler Package Storage

**Status:** verified package-storage migration in a separately staged native Golden Master build. No accepted Arcade or Golden Master archive was modified. This is **not** complete unlimited native gameplay support.

## Shipped in GitHub

- `dynamic_packages.[ch]`: sparse, hash-indexed C11 owner of independently allocated records, stable addresses during index growth, delete/reinsert, automatic cleanup, explicit allocation-failure results.
- `test_dynamic_packages.c`: 10,000 sparse IDs plus original 12 stable pointers, cleanup and collision/resize regression.
- `native_pkg_dynamic_probe.c`: test driver for staged **real native** package lookup above slot 44. Source expects `native/src/engine.h` and fixture pak copies, so it is **not included** in the standalone CI build.
- `.github/workflows/cp389-dynamic-packages.yml`: Clang C11 optimized, LLVM IR, AddressSanitizer, UndefinedBehaviorSanitizer.

## Native staged engine outcome

The full native package integration is supplied as the **reversible unified patch `cp389_native_dynamic.patch` inside the CP389 checkpoint ZIP**. It operates on a staged source tree after the CP388 native bridge has been applied. The protected Golden Master remains unchanged.

The native patch replaces `pkg_wrestler pkg[ENG_WS_EXT_MAX]` and its fixed clone/ALT arrays with sparse per-ID `pkg_bundle` records. It also converts per-package holder calibration, victim offsets, and depth metadata to independent allocations and installs shutdown cleanup. The fixed native **match renderer** limits are separate.

Results, verified locally using Clang 17:
- Native engine rebuilt successfully.
- Real native `.pak` parsing at IDs **100** and **4096**, using **temporary copies of stock 03.pak** as synthetic fixtures, returned matching HP, walk, palette, grids.
- High-ID package calibration/victim offsets/depth lookups passed.
- Existing native `--cap0-probe` passed.
- Native `--selftest --frames 1200` matched protected digest `74c7ed06cbd31352`.
- Native stock intro 320×240 PPM matched CP388 **byte-for-byte** (SHA256 `0eadc66d566f6075ba4a4a8338c1c7b667b149f18a8bc89bee7020597e44a2f9`).
- Standalone dynamic store passed strict Clang optimized and ASan/UBSan tests with LLVM IR emission. The instrumented native package source compiled to an object. A complete sanitized native engine link did **not** finish within execution limits and is not claimed to have passed.

## Remaining legacy restrictions

There are **58 `ENG_WS_EXT_MAX` occurrences in 11 engine source files** following the package-storage migration, including character selection, sprite code, animations, match composition and editing. In particular, `ENG_WS_EXT_MAX=44` still governs active native wrestler IDs and some art/tile-bank pathways; the dynamic manager does **not** make them playable.

The original package record includes 1,024 pose entries, so 10,000 *simultaneously loaded graphical package records* would be impractical. The successful 10,000-record test uses a small synthetic payload, proving sparse allocation/lookup architecture rather than graphical memory fitness.

The original editor reload's frame-retention behaviour can still leak memory on repeated reloads; safe-point reclamation belongs in the next lifecycle pass. Native out-of-memory currently exits explicitly rather than silently substituting a different wrestler.

Next: **CP390**, virtualise active match identifiers and asset bindings, then remove the remaining fixed-ID render/composition restrictions with complete visual/contact regression.
