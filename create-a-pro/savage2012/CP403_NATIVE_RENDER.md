# CP403 — Native pixel bridge and staged in-ring rendering (WIP)

The recovered original 2012 Randy Savage donor's exact idle.sst bytes were decoded through CP399's C11 SST converter to a local RGBA PAM frame. CP403 adds savage_pixels.[ch] to validate exact P7 PAM source dimensions against the CP402 generation-checked draw command. It scales by **41/100 nearest-neighbour** and blends RGBA over the native 32-bit framebuffer. Commercial donor pixels are **not committed**.

### Verified locally
- Clang 17 full native engine build on an isolated stage, using the privately supplied Golden Master tooling and SDL2 headers. The protected archive and CP380 remained unchanged.
- Strict optimized C11 + ASan/UBSan pixel-contract unit tests PASS, LLVM IR emitted.
- Compile-time gated SWF_SAVAGE_PREVIEW patch hooks after the engine's real wf_video_draw() call. The debug source path requires an explicit SWF_SAVAGE_PREVIEW_PAM environment variable.
- Native **320x240 ring screenshots** with and without the original Savage idle pixels, both at frame 180. 2,558 pixels changed; all inside x=133..185, y=96..194. Outside this region the stock image is pixel-identical.
- 1,200-frame native engine selftest unchanged at digest 74c7ed06cbd31352, even with optional source overlay active.

### Reproduce on isolated native stage
1. Source and tools must come from the privately held original Golden Master, not the release main branch. Preserve the originals.
2. Decode authorized original idle.sst using the CP399 sst_decode into a *private* idle.pam.
3. Into an isolated native/src/ stage copy: add savage_anim.[ch], savage_tracks.inc, savage_player.[ch], savage_pixels.[ch] and native_preview/savage_preview.c.
4. From the staged parent directory containing native/, apply patch -p1 < native_render_hook.patch. Then build with Clang and DEFS=-DSWF_SAVAGE_PREVIEW in native/.
5. Run: SWF_SAVAGE_PREVIEW_PAM=/private/idle.pam SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./wfengine --headless --no-front --frames 180 --shot /tmp/savage_preview.png
6. Compare against the same run without SWF_SAVAGE_PREVIEW_PAM; then run the 1,200-frame selftest.

### Non-certification / blockers
This is genuine native **framebuffer output**, but is a screen-space diagnostic overlay, **not** playable in-world wrestler rendering: no game actor-to-camera projection, occlusion behind the ropes, timing, movement collision, victim reactions, dedicated package/pose/AI, HUD or gimmick flow. Current rendering passes in front of ring elements, which is not accepted as a final implementation. Only 54 of 608 original source frames have named animation mappings. Native visual *asset integration* is demonstrated; no gameplay visual pass has been issued.

Do not modify Golden Master, CP380 Arcade Master or Royal Rumble. Keep draft PR #37 unmerged.
