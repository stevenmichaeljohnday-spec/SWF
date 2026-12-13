# CP417 — Reciprocal native animation, source-true art and preserved 1991 rendering

Engineering checkpoint, not certified combat implementation. Original Golden Master and CP380 Arcade Master untouched; no Royal Rumble source modifications.

## Implementation
* Uses each of 38 WrestleFest Premium 2012 wrestler-specific SST pose mapping tables at exactly 41% scale.
* Imported two recovered reciprocal animation groups: Backbreaker source pairs 91/92 and DDT source pairs 103/104.
* 645 independent nonblank source-derived poses newly staged, 103 visible role tracks across 38 performers.
* Original source mappings mark 49 of 152 potential role tracks `none_sprite`. Preserve these as unsupported/invisible, not invented or cloned motions.
* 370 valid Backbreaker attacker/victim actor combinations and 629 DDT combinations by source visibility. Compatibility alone is not attackability nor fully integrated moves.
* Dual-track native renderer preview uses actor slot 640..665, source attacker/victim sequence, original source x-offset scaled at 41%, experimental floor phase bins 14 attacker/12 victim. Renderer gated behind `WF2012_PAIR_PREVIEW`.
* Before final export, an append-only sprite merge retained all 3,344 original poses' tile-index and palette bytes and added 645 pair poses. Other palette details were quantized to existing palettes when necessary.
* `cp417merged` native profile overlays `cp4132012`, `cp415portraits`, `cp417merged`, preserving original HUD and character selection portrait support.

## Evidence and limits
* Native Clang build passed; 38/38 re-ingested module and packed wrestler assets passed.
* 19 real native matches covering 38 characters: 19/19 new-vs-CP415 headless framebuffer pairs pixel identical when new previews off.
* Native 1,200 frame selftest baseline remains `74c7ed06cbd31352`.
* Two 14-frame GIFs were captured from actual native framebuffers: Jake Roberts attacking Mr Perfect (Backbreaker) and Mr Perfect attacking Jake Roberts (DDT). No AI.
* Royal Rumble `rumble.c` SHA256 unchanged: `eded5b1952d52420d41430f0aa60af96310268a81242e5c3e5a71b1d66930e64`.
* Clang UBSan and ASan tested source-only preview; Clang LLVM IR generated; GitHub workflows track further CI/Ghidra.
* Neither original 2012 pacing nor source MoveID->animation binding, collision, pin/reversal, damage, grappling state or AI execution is certified. This is a sprite renderer laboratory and native two-actor composition capability. Existing stock combat inheritance remains.
* Full native-engine ASan runtime not certified.

## Next
Verify actual source animation state/move linkage and timing, then integrate paired frames into native combat state machine instead of frame-index preview. Roll out to the complete Wrestler Factory library using per-character role availability.
