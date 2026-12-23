# CP470 — opt-in native in-ring framebuffer bridge
Date: 14 December 2026; parent CP469, 76% project baseline.

## Implemented
- Added `cp470_native_ring_bridge.[ch]` as an opt-in post-render diagnostic interface. It consumes a caller-supplied framebuffer from the **actual** native `eng_render_frame` renderer, but deliberately does not install into the protected engine or claim any actual live match capture.
- C11 adapter checks live-match/ring-scene/native-frame-complete gates, verified compositor/source-plan inputs, actual width/height (320x240 or variable zoom up to 512x384), and framebuffer capacity. All other contexts return without drawing.
- Connects CP469 authenticated independent per-wrestler geometry compositor to the supplied native RGB framebuffer. Maintains CP469 atomic failure/no partial-write contract. No change to native wrestler slots, sprite dispatch, animation engine, collision, AI or damage.
- Explicitly preserves non-certification of foot placement, contact positioning, animation timing and native combat.

## Local verification
- Strict Clang 17 C11 `-Wall -Wextra -Werror -pedantic -O2`: PASS.
- Clang 17 AddressSanitizer + UndefinedBehaviorSanitizer: PASS.
- LLVM IR generated: `swf470_render_ring_overlay` symbol present.
- Mock compositor boundary test PASS: 320x240 and 512x384 native-style compact RGB buffers, block outside ring, fail closed on artwork missing and insufficient framebuffer capacity. The mock is explicitly **not** a real paired-source asset or native combat gameplay test.

## Native renderer review
The supplied `native/src/render.c` has `eng_render_frame(const eng_state*,uint32_t*,int)` and uses `wf_view_w()`/`wf_view_h()` for variable render dimensions. Its maximum output backing buffer is 512x384. `pitch` is ignored and the framebuffer is packed at current view width. Supply actual view dimensions after rendering. Direct installation into the live native ring has **not** yet occurred.

## Next gates
1. Integrate reversible opt-in native call site with real source-bank and geometry provider.
2. Capture native 1991 ring frame before and after overlay; validate source identity and alignment.
3. Measure soles and paired contact landmarks and verify source-authored animation timing, impact and recovery.
4. Do not certify native gameplay without actual live-combat evidence.

## Immutable protections
No modifications to CP125, CP380, Royal Rumble, original approved wrestler geometry, original 41% source art, or stock gameplay. Progress stays 76%.
