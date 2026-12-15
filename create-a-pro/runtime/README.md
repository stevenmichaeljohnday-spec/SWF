# CP388 — CAP0 native runtime bridge (13 December 2026)

**Status: executable, opt-in C runtime adapter plus a successfully rebuilt STAGED native Golden Master engine. It is NOT a new playable wrestler certification.**

## What now works

- Runtime profile -> integer match-slot binding with a copied profile (no mutable alias to CAP0 or its source).
- CAP0 move-map entries take precedence inside the **actual** native `eng_ws_move8()` package dispatch, when a verified configuration is explicitly bound.
- CAP0 walk/run/HP factors can be applied at the existing `eng_pkg_stat()` lookup; fixed-point integer scaling, capped to the original byte/word ranges.
- For expanded slots, `eng_ws_base()` can temporarily return an explicit stock ROM compatibility row for unported per-wrestler tables. **This is a temporary compatibility shim, not independent full animation/AI/physics.**
- Original stock wrestler IDs are completely unchanged when the optional session is detached. Stock slot override requires an explicitly matching original stock snapshot, its original slot and ROM base.
- Preview/incomplete sprites cannot attach to the live native package dispatcher. Replacing or cloning the sprite invalidates release certification.
- The match binding count is caller-supplied, but the existing native engine still has `ENG_WS_EXT_MAX=44`; this patch **does not lift** that native limit.

## Native Golden Master staging evidence

Source: user-supplied `SWF Golden Master.zip` with `native/src/package.c`, `native/src/main.c`, `native/Makefile` and a new `native/src/cap0_probe.c`. An entirely separate staging tree was used. Neither the archive nor CP380 nor Royal Rumble changed.

`native_engine_integration.patch` was generated as an exact unified diff from the original archive and tested with `patch -p1 --dry-run`; applying it produced byte-identical staged files.

- Full native engine rebuilt with **Clang 17**, original SDL2 2.30.12 headers, system SDL2 shared library, libpng.
- `./wfengine --cap0-probe` output: `CAP0 native package dispatch: move=0x5A run=48 stock_base=3 PASS`. This enters the original `eng_ws_move8`, `eng_pkg_stat`, `eng_ws_base` functions, not just a mock callback.
- `./wfengine --selftest --frames 1200`: `selftest: 1200 frames digest 74c7ed06cbd31352`, **byte-identical** to the Golden Master baseline.
- `--headless --frames 180 --shot`: native 320×240 rendered stock presentation was manually visually inspected; crowd, ring, wrestlers and announcer displayed. It is a **stock introductory presentation**, NOT a CAP0 wrestler in-match visual certification.
- GitHub Actions executes independent C11 Clang 17 optimized + sanitizer runtime binding tests and LLVM IR emission. A separate source-level native rebuild with the Golden Master files was performed locally because protected native source is not committed to GitHub.

**Important:** The `--cap0-probe` test artificially marks a tiny test sprite record as logically verified to exercise dispatch; it does not prove that graphics or contact animations exist. No new CAP0 wrestler may be declared visually certified from this probe.

## Reapply on development copy only

From a working root containing *both* the original `native/` tree and `create-a-pro/`:

```sh
patch -p1 --dry-run < create-a-pro/runtime/native_engine_integration.patch
patch -p1 < create-a-pro/runtime/native_engine_integration.patch
cd native
make CC=clang wfengine
./wfengine --cap0-probe
./wfengine --selftest --frames 1200
```

This does NOT authorize merging into the protected Golden Master. Requires SDL2 and libpng installed on the build machine.

## Next development priorities

1. Replace `rom_base` compatibility fallback with independent CAP0 coverage for *all* per-wrestler tables: AI strategy, match stats, body classes, throw matrices, reaction geometry and hitboxes.
2. Connect CAP0 animation maps, sprites, opponent pair frames and gimmick/portrait displays to real native renderer.
3. Load an independently generated Randy Savage sprite package, then certify a rendered match and signature moves.
4. Capture and verify full original 12-wrestler state snapshots before opt-in stock CAP0 migration.
5. Move away from the 44 native package slots without impacting accepted match object-count rules.

**Acceptance condition:** native visual, collision and contact checks plus gameplay before any new wrestler marked playable. CP380 and the Golden Master remain pristine.
