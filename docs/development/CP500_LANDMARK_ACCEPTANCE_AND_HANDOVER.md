# CP500 — Landmark Native Scene Controller: Verified Acceptance & Consolidated Handover
Date: 2026-12-15. **CP500 native scene subsystem accepted; full live-gameplay hook and original RetroMania runtime parity NOT accepted.**

## Exact verified result
- 8 RetroMania original-pixel room packets converted to SWF500P1 with preserved RGBA bytes and original recorded source depth. Scene packet reconstruction is reproducible from CP499 and CP482.
- SDL2 native scene controller stages, commits or aborts arena changes without corrupting active scene; dynamic actors sort by draw depth with source under/over layers. Transparent/opaque blending, clip, malformed packet rejection, visibility, actor movement and feature-off pass-through validated.
- 16 full 1680×720 native scene frame comparisons across 8 arenas, totaling **19,353,600 exact reference pixels** (CP499 provisional native source baseline, NOT a live RetroMania runtime oracle). bWo, RetroPalooza, school, beach figure, beach stomp, Blitz Pro Beach, TMG, Retro World Expo.
- Original RetroMania actor `spr_AxIdle` ordinal zero, source atlas `ax_0.yytex`, 140×140 original RGBA SHA256 `8428dda55dee53468a6a3f1fa9d0732707af1f2c78fca38475a8c5c0aab8c569`. Two-room actor transition screenshot included, no generative pixels.
- Native bridge compiles both with the CP125 Golden Master actual `scene.h`/`layer.h` interface and standalone CI contract. It denies usage unless host explicitly enables the module, selects independent native layer, is in MATCH scene and is **not** Royal Rumble.
- CP125 declares `wf_layer_native()` but does not define it. Link-safe weak-symbol fallback added and independently tested; absent means fail closed. This explicitly prevents the protected master from gaining non-native functionality.
- A **scratch copy** of the entire CP125 native engine was rebuilt with Clang and the CP500 source **linked into it**. Full 16-frame headless selftest digest before and after extension: `4e5c957e6836df08`. Symbols `swf500_engine_match_layer_render`, `swf500_runtime_commit`, `swf500_runtime_render` present in linked ELF. However no actual gameplay render callback is patched/invoking the new module: do **not** claim playable in-game arena integration.
- Both local and GitHub CI: strict Clang C11, LLVM IR, SDL2 dummy video, ASAN/UBSAN, bridge boundary tests PASS. GitHub Ghidra 12.2 checksum-verified headless pass with `SWF_CP500_GHIDRA_SCENE_BRIDGE_PASS`. Latest verified **run 49538604793**; includes weak-fallback regression test `SWF_CP500_WEAK_NATIVE_LAYER_PASS`.
- Source unresolved: TMG sprite 12762 and Retro World Expo sprite 17505. Static room visibility/draw event correctness, real-time actor timing, game-loop integration, final RetroMania artistic treatment remain unapproved.
- Original protected Golden Master ZIP SHA256 `c7d97fe2d3478663f8b060c6b555d36a71f49f92e210f3fc5a12776f299064cc`; CP380 and Royal Rumble untouched.

## Authoritative resource links, never ask to rediscover
- CP500 **verified source archive** Google Drive: https://drive.google.com/file/d/1yQC58tBEYugmA39mBmYrsMMdCJG4ao5F/view
- CP500 source ZIP SHA256: `0f21dbcde859840e602c726fb63fce92449acd5f23fb40582dc7278aa030fdd1`, 1,852,965 bytes; 41 entries, ZIP integrity tested; Drive copy downloaded and hash matched locally.
- CP500 final Ghidra / LLVM CI evidence: https://drive.google.com/file/d/1_TXt6DwqnTlfL2tVLuyZftw8xAHMRK3w/view
- [Latest passing CP500 GitHub workflow](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49538604793), Ghidra marker in job logs.
- CP500 code: https://github.com/stevenmichaeljohnday-spec/SWF/tree/cp381-create-a-pro/create-a-pro/cp500
- Source commit with weak fallback: `f4919c9b14a4a3e8e2f6b5059d0fd4aae5a06e01`.
- PR #37 (concurrent Japanese donor development; never rewrite concurrent branch history): https://github.com/stevenmichaeljohnday-spec/SWF/pull/37
- CP499 original static source scene master: https://drive.google.com/file/d/1HjoPmLfFiuthiCEYlAiBv2xChP0UDnom/view (SHA256 `5ea13fbf646b22f002278abae7e2d896c73946a5a46258be51b993d0a3561636`).
- CP498 original room/layer sprite registry: https://drive.google.com/file/d/1rXAQwoQrK5YXhFDYyO_OQ8uWtJByn4fs/view
- CP497 foundation: https://drive.google.com/file/d/1JJSN-GSdoLQudIcflXZ7829rapIM610a/view
- CP482 original texture/source reference: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q
- Mandatory handover and resource registry: https://docs.google.com/document/d/1A8wKQL-G5NDSIgsb8gomTaKDo_aex8X9EP3QXFZ-WGk/edit

## Restore and reproduce
1. Download and unzip CP500 source archive. Restore CP499 side-by-side in `../CP499/native/scenes` (including .swf499 source packets and .native.rgba evidence).
2. In CP500: `python3 src/export_v2_packets.py` upgrades eight packets with independent RGBA source SHA checks. 100+ MB of original-pixel stage payloads are **not** unnecessarily duplicated in CP500 ZIP; CP499 archive supplies them.
3. `GM_HEADERS=/path/to/extracted/CP125/native/src SDL2_INC=/path/to/SDL2/include SDL2_LIB=-lSDL2 bash tests/run_tests.sh` replays source scenes and tests interface against actual GM headers; omit GM_HEADERS to test fallback CI ABI. On a machine with full SDL2 dev package use default include/lib switches. Ghidra runs remotely via workflow.
4. Full original copied-engine link test uses Golden Master ZIP in isolated scratch dir; add the five CP500 engine-bridge/module sources to its copied `native/src`, compile with Clang `-DSWF500_USE_ORIGINAL_GM_HEADERS`; execute `--selftest --frames 16`, compare digest. **Never modify the protected ZIP or main arcade code.**
5. Verify SHA256SUMS.txt and Ghidra CI artifact linked above.

## CP501 precisely starts here
Implement a **separate independent-native-game** renderer callback that actually calls `swf500_engine_match_layer_render`; resolve live actor sprites / timing and donor runtime visibility via real source/Ghidra analysis, prove gameplay continuity in a running native test, address missing source atlas entries, obtain artistic treatment sign-off. Keep Golden Master, CP380, Royal Rumble unchanged. Preserve ~78% overall and ~70% RetroMania earlier *estimates* pending defensible re-estimation rather than inflating them at CP500.
