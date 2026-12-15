# CP499 Native SDL2 source-pixel arena renderer

## Status

Standalone native prototype, not yet wired to the protected Super WrestleFest engine. Uses original RetroMania sprites to construct eight deterministic **static** room compositions. Does not clone the donor game engine and does not assert original live visibility, original gameplay render, approved look or dynamic wrestler states.

## Exact local evidence, 15 December 2026

- Source RetroMania `data.win` SHA256: `f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10`.
- Native C/SDL2 renderer `swf499_sdl_renderer.c` compiles with strict Clang C11, emits LLVM IR, runs on an SDL2 dummy video driver, and passes AddressSanitizer and UndefinedBehaviorSanitizer.
- Asset packets are exported from donor YYTEX source crop frames and CP498 room-layer and asset-placement registries using `export_scene_pack.py`.
- Eight scenes spanning 443 source sprite placements (bWo 50, RetroPalooza 55, school 37, beach wrestling figure 61, beach stomp 61, Blitz Pro Beach 61, TMG 61, Retro World Expo 57) produce **exact RGBA byte matches** with independently recomputed CP499 Pillow source composites (1,209,600 pixels per scene, zero different pixels). Two additional references in TMG and Retro World Expo have missing external atlas files and are explicitly excluded in BOTH paths (not certified). This is equality with OUR independent static compositor, not the original game's runtime.
- Source artwork is not altered, generated or retouched. Scene packet retains each RGBA layer separately. Native code independently composites the pixels in depth order and only then presents them through SDL2.
- `test_native_scene.py` runs standalone independent fixture cases for normal alpha, opaque overwrite, clipping, blank frames, eight malformed inputs, and SDL2 dummy display.

## Local restore and replay

1. Restore CP482 original donor master in sibling `CP482/` and CP498 static registry in sibling `CP498/`. Keep protected Gold Master/CP380/Royal Rumble untouched.
2. Provide SDL2 headers and `libSDL2` installed by your distribution, or local `/mnt/data/SDL2-2.30.12(1).zip` header extraction.
3. Compile native renderer: `clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic -I/path/to/SDL2/include swf499_sdl_renderer.c -lSDL2 -o swf499_renderer`.
4. Create source RGBA packets: `python3 export_scene_pack.py /path/to/CP482 rm_bwoRing`, repeat for `rm_RetropaloozaRing`. Each packet is `SWF499P1` header plus little-endian position, canvas dimensions and raw sprite RGBA per source record.
5. Produce native RGBA buffer: `SDL_VIDEODRIVER=dummy ./swf499_renderer scenes/rm_bwoRing.swf499 scenes/rm_bwoRing.native.rgba --display`.
6. Compare exact pixels to CP499 `previews/*_frame0_source_composite_PROVISIONAL.png` with `python3 verify_native_matches.py` (Pillow required); or set `CP482_SOURCE=/path/to/CP482`, `SDL2_INC=/path/to/SDL2/include` and run `./run_tests.sh`.
7. CI workflow `.github/workflows/cp499-native-scene-ghidra.yml` runs strict Clang/LLVM, self-contained fixture tests, sanitizers and Ghidra 12.2 symbol recovery on the GitHub runner. Ghidra validates the compiled native module structure, **not** the donor application's runtime semantics.

## Next CP500 substantive target

Determine donor room visibility and native dynamic actor hooks in parallel; connect this SDL2 static scene compositor to the independent Super WrestleFest engine's scene layer system behind a feature flag, without altering CP125/CP380 or Royal Rumble. Do not claim certified runtime scene parity without source-accurate draw/event testing.

## Project continuity

[PR #37](https://github.com/stevenmichaeljohnday-spec/SWF/pull/37), [CP499 donor WIP archive](https://drive.google.com/file/d/1BLinrfE_KTtvkA1yfyU6F8qALagbcnE_/view), [handover protocol](https://github.com/stevenmichaeljohnday-spec/SWF/blob/cp381-create-a-pro/docs/HANDOVER_PROTOCOL.md).
