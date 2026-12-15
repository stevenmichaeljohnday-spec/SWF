# CP511 WIP — Full-colour Wrestler Factory native RGBA bridge

## Scope and approvals

- **User-approved decision:** native WrestleFest art direction, no enforced 1991 palette/colour restriction. Full-colour British Bulldog master is retained **pixel-for-pixel** (52 × 94, 2,255 visible colours), and Savage's existing 2012 donor-derived art (54 × 99, 90 visible colours) is unchanged.
- `swf_factory_rgba.c/.h` loads PNGs to native RGBA8, supports transparency and alpha blending into the engine's 32-bit ARGB8888 framebuffer without quantisation.
- `--factory-preview DIR OUT.png` is a diagnostic mode in the **staged authentic native engine**. It runs the real game simulation, draws a real native arena frame, then composites the two original approved artworks into that frame without modifying their pixels or actor tables. For an arena-only background use `WF_BAKE_ARENA=1` and `--drive script --frames 150`.
- The preview is **not a playable wrestler**: sprite placement is fixed and independent of actor coordinates; there is no animation, collision, grappling or AI binding. Explicitly label exported frame as diagnostic.

## Reproduction

1. Extract user-supplied `SWF Golden Master.zip` to a fresh staging tree (never overwrite Golden Master).
2. Apply existing `create-a-pro/cp511/factory/apply_native_factory_probe.py STAGING/native` at CP511 to install `--factory-audit`.
3. Apply `python3 create-a-pro/cp511/rgba/apply_native_rgba_preview.py STAGING/native` to install the RGBA interface and `--factory-preview`.
4. Compile from staged native directory: `clang -O0 -g0 -w -I/path/to/SDL-parent -I/path/to/SDL/include -Isrc -o buildcp/wfengine-rgba src/*.c src/vendor/*.c tools/*.c -lm -lpng /usr/lib/x86_64-linux-gnu/libSDL2-2.0.so.0`.
5. Run `./buildcp/wfengine-rgba --factory-audit DIRECTORY_WITH_assets/` and `./buildcp/wfengine-rgba --selftest --frames 1200`. Digest must be exactly `74c7ed06cbd31352`.
6. Run `WF_BAKE_ARENA=1 ./buildcp/wfengine-rgba --headless --no-front --drive script --frames 150 --factory-preview DIRECTORY_WITH_assets/ preview.png`.
7. Standalone Clang/ASan/UBSan/LLVM: `bash create-a-pro/cp511/rgba/tests/run_ci.sh`.

## Status

Passed: real native engine Clang rebuild, original 1,200-frame selftest regression, actual game-arena background and approved two master artworks rendered using libpng in the native framebuffer, fixture-based alpha blending and malformed PNG rejections, compiler sanitizers and LLVM intermediate representation.

Not passed/not claimed: live dynamic actor connection, sprite bank integration, animation synchronisation, stock sprite suppression, independent selection/play, actual combat visual acceptance, or new Ghidra analysis of this RGBA bridge. The remote existing CP511 Ghidra job separately verifies older native registration symbols.

All original protected archives remain untouched. Do not promote this WIP to a completed checkpoint.
