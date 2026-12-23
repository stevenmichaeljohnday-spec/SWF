# Super WrestleFest CP444 — full-library source art in actual native match renderer

**Date:** 2026-12-14. **Parent:** CP443 commit `90e1baa5e7af99c857bfc8018fe486f44c81fb71`, PR #37 `cp381-create-a-pro`.

## Material advancement from CP443

The original CP443 269-animation, 38-wrestler source bank **and the two authentic CP435/436 WWF Superstars (1989) source poses** are connected through a reusable **C11/libpng framebuffer compositor** to actual, rebuilt native WWF WrestleFest 1991 match rendering (in an isolated CP380 scratch clone only). The file keys resolve the original 23,339 imported individual 2012 artwork images. The original 2012 source's 41% scaled sprite widths, heights, x/y offsets, and ordered sample ordinals are used. Verified original WWF Superstars PNGs are drawn at source 100% without resizing, through the same alpha-blend and cache implementation. Alpha-compositing supports clipping, horizontal flip, transparent PNGs and reusable 12-frame decode cache. The native adapter is opt-in and supports **four independently selected source actors** at the same time, not just the previous single-move artwork.

### Verified real-source tests

- Clang17, strict C11 with AddressSanitizer and UBSan: the entire **38-actor original CP443 binary** was loaded; a non-placeholder authentic PNG was rendered for every recovered wrestler. **10 distinct independent cross-wrestler source paired samples** completed with the original 2012 opposing-animation relationship. Sample source-only frames were selected for validation, **not new combat moves**.
- Source placeholder cases were explicitly vetoed, with clipping bounds, alpha compositing, flipped poses, and nonexistent assets covered by strict synthetic tests.
- The actual **full, user-supplied native CP380 engine** was rebuilt with Clang from an isolated clone of the original six ZIP parts. Source files in the original archives are unchanged. The scratch patch attaches a renderer hook after `wf_video_draw` and a stock-body suppression hook in `sprite.c` that is activated **only** when the source PNG's dimensions, cropped visible alpha region, native object and original source frame are validated. Otherwise stock remains.
- The full native 1200-frame selftest digest remains the **unchanged expected `74c7ed06cbd31352`**. The native match framebuffer with the feature disabled is bitwise identical to the original scratch baseline. The mixed-source 600-frame screenshot differs by **14,856 RGB pixels**, entirely attributable to this opt-in rendering laboratory. `src/rumble.c` SHA256 remains `1e2ac845407f8e4fc599606718e10604d57b3181bb251ef8e9352d5c02a7f91f`.
- Real native, original commercial-art ring captures were generated at frame 600 (`native_baseline_600.png`, `native_four_source_600.png`, `native_mixed_2012_1989_600.png`). Four selected source figures were **Randy Savage, Jake the Snake, Hawk, Animal**, each from its own verified 2012 source. Their original art renders in the actual 1991 match framebuffer in lieu of the selected stock object's body, under explicit lab flags. No generative images.
- The mixed-source preview also passed with **2012 Savage and Jake** at original-verified 41% beside **original 1989 Hogan and André** at original 100%, all four rendered in the SAME native WrestleFest framebuffer. The 1989 stills are genuine verified original Technos single poses, not donor-timed animations. Raw image drawing uses the same alpha compositor, source-key cache, dimension checks and native fallback as 2012.
- This is **visual renderer integration**, not authentic source gameplay integration. Source playback timing is deliberately lab-selected (`WF2012_NATIVE_BULK_STEP=5`), NOT donor-measured. Gameplay remains the original native 1991 actor states, movement, collisions, throws, damage, AI, and recovery. The source figures are currently visual substitutions on temporary stock-controlled objects. Native character identity, feet/contact alignment, source-specific frames, layer ordering, camera variations and measured frame cadence need gameplay verification before full independent roster promotion.

### Native laboratory configuration

```bash
# Copy source-only files into scratch engine via cp444_attach_renderer.py.
# Requires /mnt/data/CP444_scratch/CP444_SCRATCH_ONLY marker.
WF2012_LAB_ENABLE=1 WF2012_NATIVE_BULK_PREVIEW=1 \
WF2012_NATIVE_BULK_REPLACE=1 \
WF2012_SOURCE_BANK=/private/wf2012_source_animations.bin \
WF2012_SOURCE_FRAMES=/private/2012_41pct_png_frames \
WF2012_NATIVE_BULK_STEP=5 \
WF2012_NATIVE_BULK_ACTOR0='Randy Savage' WF2012_NATIVE_BULK_ANIM0=1 \
WF2012_NATIVE_BULK_ACTOR1='Jake the Snake' WF2012_NATIVE_BULK_ANIM1=1 \
WF_NATIVE_SOURCE_KIND2=superstars1989 WF_NATIVE_SOURCE_KEY2=3a0a7d72aab17235 \
WF_NATIVE_SOURCE_WIDTH2=44 WF_NATIVE_SOURCE_HEIGHT2=87 WF_NATIVE_SOURCE_SCALE2=100 \
WF_NATIVE_SOURCE_KIND3=superstars1989 WF_NATIVE_SOURCE_KEY3=6ed803ae97ef88e0 \
WF_NATIVE_SOURCE_WIDTH3=49 WF_NATIVE_SOURCE_HEIGHT3=102 WF_NATIVE_SOURCE_SCALE3=100 \
./wfengine --no-front --headless --frames 600 --shot /private/native_four_source_600.ppm
```

These *source* actor names and IDs are deliberately explicit. They are NOT any native wrestler ID, no 2012 animation ID is asserted to mean a 1991 native combat move, and we do not replace original selectable profiles.

The opt-in renderer only renders during native match scenes, excluding demo and front ends and excluding Royal Rumble. It must not modify protected original Golden Master/CP380 archives, nor the Royal Rumble renderer or gameplay. Both original archives are intact; native code changes are made on a scratch copy. The attached integration Python script refuses unmarked/non-scratch targets.

### Cross-game workstreams retained

- WWF Superstars: genuine original Hogan and André poses now render in the *same native ring* as two 2012 actors via the shared compositor. Six other original 1989 source identities still need full source poses, and neither Hogan nor André has source-authentic full animation sequences or independent combat yet.
- RetroMania: CP419 recovered original resource/symbol library remains intact; gameplay semantics remain unverified without full original `data.win` and dynamic verification. Never substitute 2012 status IDs as RetroMania move IDs.
- 2012: direct generic source compositor now works for all 38 artwork identities, but **complete 38 independent playable wrestlers = 0**. Original 2012 runtime still blocked on genuine GLES2.

### Next engineering improvements

1. Replace temporary per-match object-to-source-name lab assignments with **independent expanded native actor identity mapping and selectable wrestler entries**, and connect source animation selection to **measured native actions** rather than developer-selected animation ordinals.
2. Implement engine-compatible native sprite layering/occlusion, calibrated ring-floor and pair contact geometry, and appropriate per-actor anchor calibration; visually verify actual combat after source pose substitution. The 1989 preview uses a provisional bottom-centre anchor, not an authored complete pose map.
3. Batch-transfer the 6,607 fully populated source clips into per-actor packages, integrate families of moves systematically, and enrich 1989/RetroMania recovery in parallel.

**Overall project completion 70% provisional**, not raised by preliminary visuals. Golden Master, CP380, and Royal Rumble remain untouched.
