# CP471 — Native ring source-art integration diagnostic (14 December 2026)

Parent: CP470, overall project baseline 76%, draft development PR #37.

## Actual engine evidence (NOT synthetic match gameplay)

- The user-supplied CP125 Golden Master native engine was extracted into an **isolated** working directory. An unmodified native binary at frame 180 rendered a genuine 320x240 match image, SHA256 `d8411ab285149f3ed1563b9be0de2b021c8aba35ac721cd3a5f543473679b10e`.
- The full actual native engine was independently rebuilt using **Clang 17** and user-supplied SDL2 2.30.12 headers, linking the available SDL2 runtime. Its frame-180 image was **byte-for-byte identical** to the original executable.
- A reversible `cp471_staged_native_render.patch` was applied to the **isolated native renderer only**. It adds a wholly opt-in call after genuine `eng_render_frame` and only when active in a match scene, with `SWF471_DIAG_SOURCE_ARGB` explicitly set.
- The added `cp471_native_capture.c` validates exact 54x99x4 original CP468 Savage 41%-scale ARGB bytes against SHA256 `371f45926ba55ae209079fc10394f00868817d76eb4201f83c46fb857f5fb04d`, rejecting changed/missing assets.
- Source position is from the real native wrestler's `st->obj[0].sx/sy` with separately configurable `SWF471_DIAG_X_SHIFT=65` and `SWF471_DIAG_FOOT_DY=80` for **diagnostic preview only**. The offset is NOT a measured actual foot pose, NOT a collision coordinate, and MUST NOT be accepted as certified alignment.
- Geometry uses the existing CP468 universal-calibration module after the established 41% source scaling. Savage 72 inches/97 px is explicitly a **provisional hypothesis**, NOT approved. Original CP448 references (Hogan 106 px and André 118 px) remain immutable. The source is not recoloured, redrawn or generated.
- The screenshot `native_ring_savage_separated.png` shows original reviewed source pixels drawn atop the native ring backdrop by the Clang-built staged native engine. The stock wrestlers are still visible, so this is not an independent playable Savage, not a genuine attacker-victim pair nor gameplay proof.

## Negative and regression evidence

- Local strict Clang C11 -Wall -Wextra -Werror -pedantic and Clang ASan/UBSan **PASS** for the checked geometry/alpha overlay and source-hash rejection tests.
- LLVM IR emitted for `swf471_preview_source_on_native_ring`.
- In the stage, with diagnostic disabled, genuine native frame-180 screenshot matches stock SHA256 **exactly**.
- Staged native **1,200-frame selftest digest** exactly `74c7ed06cbd31352` (protected expected value).
- Deliberately corrupted source byte causes rejection, nonzero native diagnostic exit, and **no diagnostic screenshot**.
- SHA-256 stage-specific evidence and PPM/PNG native screenshots are included in the consolidated Drive ZIP. No proprietary source-art bytes or Golden Master executable are committed to GitHub.
- Ghidra 12.2 workflow analyses compiled SWF diagnostic sources and CP468/CP448 dependencies. Full actual-native binary was rebuilt locally; do not assert Ghidra native full-engine scan unless that verification is actually performed.

## Compilation/reproduction requirements

Extract CP125 Golden Master into a NEW staging root; place `cp471_native_capture.[ch]` and `cp471_ring_source_probe.[ch]` at the staging root (so `native/src/render.c` includes `../../cp471_native_capture.h`). Apply `patch -p1 < cp471_staged_native_render.patch`. Build full native source with Clang and add CP471 capture+overlay, existing CP468 geometry and original CP448 geometry source to the compile/link list with `-lcrypto`. Use SDL2 headers and native build dependencies. The patch only modifies the isolated copy of `native/src/render.c` and is an optional **screenshot path**, not the production match renderer dispatch.

## Unresolved certification

Actual authentic paired 2012 animation source banks, event timing, victim/attacker contact landmarks, native move dispatch, independent character collision, real foot contact, shadow/depth order and gameplay visual acceptance still require work. None of the CP471 screenshots or synthetic tests approve these. Next gate CP472 should map real current camera/actor hotpoint to floor anchors and integrate authentic source animation timing.

## Protections

CP125 Golden Master, CP380 Arcade Master, original 1991 wrestler geometry and Royal Rumble remain untouched. No production gameplay certification; project completion stays 76%.
