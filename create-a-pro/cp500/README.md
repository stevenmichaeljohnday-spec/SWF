# SUPER WRESTLEFEST — CP500: Native Scene Controller / Engine Boundary

**Milestone: independent native arena subsystem verified; complete game-loop integration still outstanding.**

Date: 15 December 2026. This checkpoint is an additive, opt-in extension of CP499, not a modification of the protected Golden Master (CP125), CP380 Arcade Master, or Royal Rumble. No completed gameplay parity or approved RetroMania art treatment claimed.

## What CP500 actually adds

- Feature-flagged scene controller (`src/swf500_scene.c/.h`) with source layer-depth ordering and runtime actor drawing; no default modifications to arcade or stock modes.
- Transactional room changes: stage, commit and abort; malformed packets cannot replace an active arena.
- Dynamic wrestler actor buffer accepting exact donor RGBA sprite frames, with explicit draw depth and movement. Test asset: original `spr_AxIdle` ordinal 0, 140 × 140, atlas `ax_0.yytex`, SHA256 of raw RGBA `8428dda55dee53468a6a3f1fa9d0732707af1f2c78fca38475a8c5c0aab8c569`.
- Native SDL2 host proof (`src/swf500_native_host.c`) makes successive 1680 × 720 original-pixel frames with a movable donor actor and room transition. The host has been executed locally under SDL dummy video, not linked into SWF's complete match loop.
- `src/swf500_engine_bridge.c`: fail-closed **integration boundary** referencing the Golden Master functions `wf_layer_native`, `eng_scene_get`, `eng_gs_rumble`. The module was compiled and tested against the actual protected engine headers copied temporarily into a scratch directory; protected source untouched. CI can test the documented fallback host contract without redistributing Golden Master headers.
- `src/export_v2_packets.py` upgrades the existing eight CP499 source packets to `SWF500P1` with original per-source layer depth metadata; verifies byte-for-byte original RGBA hashes and source coordinates. No image generation or sprite recolouring.
- Rigorous C tests for actor occlusion, movement, visibility, rollback, malformed data, non-native/menus/Royal Rumble exclusion, sanitizer and Clang/LLVM checks.

## Verification

`GM_HEADERS=/path/to/original/native/src SDL2_INC=/path/to/SDL2/include SDL2_LIB=-lSDL2 bash tests/run_tests.sh`.

Locally verified strict Clang C11 and LLVM IR, SDL2 software presentation, AddressSanitizer and UndefinedBehaviorSanitizer. Eight real source scenes each rendered twice with CP500; **16 comparisons, 19,353,600 RGBA pixels identical to CP499 baseline**. This is baseline equivalence with CP499's *provisional source-pixel composites*, not proof of donor original live-game draw-order/visibility or full game integration. Those two unresolved atlas references (TMG 12762; Retro World Expo 17505) remain unresolved.

## Dependency pointers and handover

- GitHub PR https://github.com/stevenmichaeljohnday-spec/SWF/pull/37, branch `cp381-create-a-pro`. Check fresh head before any write (concurrent Japanese donor work).
- CP499 original source packet archive: https://drive.google.com/file/d/1HjoPmLfFiuthiCEYlAiBv2xChP0UDnom/view
- CP498 original source registry: https://drive.google.com/file/d/1rXAQwoQrK5YXhFDYyO_OQ8uWtJByn4fs/view
- CP497 consolidated foundation: https://drive.google.com/file/d/1JJSN-GSdoLQudIcflXZ7829rapIM610a/view
- CP482 original donor source master: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q
- Handover registry: https://docs.google.com/document/d/1A8wKQL-G5NDSIgsb8gomTaKDo_aex8X9EP3QXFZ-WGk/edit
- Ghidra 12.2 official pinned release CI `src/cp500-native-scene-ghidra.yml` deployed to `.github/workflows/cp500-native-scene-ghidra.yml`; headless proof establishes native bridge symbols, **not** donor engine reverse-engineering semantics.

## Precise CP501 continuation

Add host-specific glue to the independent native engine's *actual* SDL2 video / `eng_scene` frame callback (not the protected master) and map live wrestler animation frames, timings and origin to `swf500_actor`. Recover donor runtime visibility and draw-event semantics from source/Ghidra without treating currently present provisional static sprites as automatically visible. Obtain visual approval for RetroMania treatment; preserve original-pixel donor master. Do not alter Royal Rumble. Run full integrated game from a *copy* and prove continuous scene changes and actual independent native gameplay; cannot yet claim complete integration.

## Packaging

The CP500 source package includes code, tests, thumbnails and SHA-256 manifest. It deliberately does **not** duplicate 100+ MB of source RGBA scene packets already reconstructible from CP499 and CP482. Restore original CP499 scene packets at `../CP499/native/scenes` and run `python src/export_v2_packets.py` before local eight-arena tests. The CP500 source run script can perform self-contained CI fixture tests when donor packets are unavailable. No checkpoint number added merely for administrative work.
