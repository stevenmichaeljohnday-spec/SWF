# CP415 — Independent 1991 HUD / SELECT PLAYER presentation (WIP)

Native implementation and genuine captures are in the consolidated CP415 archive. This GitHub checkpoint intentionally excludes proprietary WrestleFest 2012 art and the Golden Master ROM.

## Recovered presentation content

- Inspected the supplied WrestleFest Premium 2012 ZIP parts 02–04 and recovered exactly 38 unique original 125×125 character `avatar.png` assets.
- Converted 38 independent 80×80 SELECT PLAYER avatars, each with ≤15 colours and xBGR444-compatible palette; source characters were not regenerated.
- Added independently editable ten-character-or-shorter selection labels: `select/NN.txt` alongside `select/NN.png`.
- The HUD portraits are provisional 24×24 geometric derivatives of the same avatar files, **not a separately recovered native 2012 HUD asset set**.

## Implementation / native source patch

Apply `cp415_native_presentation.patch` to the isolated CP414 scratch-native engine source; never to Golden Master / CP380. The patch operates only in `native/src/hud.c` and `native/src/charselect.c`.

The actual 1991 HUD remains geometrically identical, including credit text, energy bars and tile placement. Actor portraits use the independent **active wrestler slot**, not the original `clone_of` stock base. The four active HUD seats own four reused 9-tile caches and palette banks 8–11 rather than a hardcoded 32-actor limit. SELECT PLAYER avatar state is sized by `ENG_WS_EXT_MAX - ENG_WS_MAX` to handle slots through 75.

## Verification from isolated native scratch engine

- 38 original source avatars located and converted. ZIP integrity tested.
- 19 genuine headless scripted native matches covered all 38 native identities; **38 unique visible actor HUD portraits** in 320×240 gameplay captures (pixel-crop SHA-256 comparison).
- Native SELECT PLAYER screenshot inspected and labels verified.
- 1,200-frame native gameplay digest **74c7ed06cbd31352**, matching prior baseline.
- Clang full normal native build PASS; Clang address/undefined-instrumented syntax check PASS; LLVM IR emitted for both edited units. **Full native sanitizer runtime not certified.**
- Rumble source SHA-256 unchanged: `eded5b1952d52420d41430f0aa60af96310268a81242e5c3e5a71b1d66930e64`.
- Sample Savage/Perfect HUD pixel diff confined to the intended two 24×24 portrait areas.
- Ghidra infrastructure passed at CP414; CP415 portrait placement was validated by native rendering rather than reverse engineering.

## Current limitation

The imported wrestlers still inherit some stock combat logic via `clone_of`; **presentation independence does not mean gameplay independence.** This milestone removes the visible Hogan HUD substitution, but the underlying combat work continues separately. 1991 palette-bank use verified for sample/current scenes, not all future modes. Imported avatar aesthetics remain provisional and can be swapped per slot without rebuilding the engine.

Overall project progress remains 67% until actual independent gameplay is certified.
