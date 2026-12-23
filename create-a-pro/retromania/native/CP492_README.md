# CP492 — Transactional native contact-to-effect dispatch (engineering WIP)

On top of the CP491 four-wrestler animation coordinator, this adds an
explicit **source-neutral** effect-authority registry and deterministic
wrestler-state application. Two separate paired animations can produce
contact/release/recovery events on the same game step, mapped to distinct
wrestlers. Contact applies *authorized* integer health damage and temporary
stun to a separate, bounded match-state model. Release and recovery increment
exactly-once lifecycle counters. Completed actions release their authority.

No event is interpreted as damage automatically. At scheduling, a fully
matched move ID, attacker/receiver identity and three independently reviewed
flags are required. At *every tick*, authorization identity and flags are
rechecked. Any mismatch rejects the tick before effects or output mutation.

All operations are **transactional**. The coordinator renders into a scratch
RGBA buffer and advances on a shadow copy; the event adapter then validates
all events and calculates bounded effects. Only after complete success are
stage pixels, diagnostics, event samples, wrestler state and the coordinator
committed. Missing source sheets, invalid pairings or tampering leave the
entire match state and caller outputs unchanged.

`test_swfrm_effect_dispatch.c` executes four synthetic original-style actors,
two concurrent distinct moves, independent clocks, a deliberately missing PNG
failure, simultaneous impacts, authorization tampering, separate recovery
counters, max-damage zero-floor saturation, and rejected invented mapping.
The private synthetic PNGs/frames are *not* actual RetroMania artwork.

Local Clang `-Wall -Wextra -Werror -pedantic`, ASan/UBSan and LLVM tests pass.
Ghidra verification is to be completed by the dedicated GitHub Actions CI.

## Explicit limits

- **Not connected to the historical 1991 engine's real combat dispatcher.**
- The synthetic effect health model is not original WrestleFest or RetroMania
  damage tuning, hitboxes, impact geometry, pinfall or submission gameplay.
- Reviewer evidence bits are asserted by a separate trusted intake process;
  this adapter is not allowed to manufacture evidence from sprite names.
- No original-source effective `image_speed` overrides, genuine runtime
  collision or opponent reactions have been independently certified here.
- No changes to protected Golden Master, CP380 Arcade Master, Royal Rumble,
  approved geometry, pixels, roster identity, or donor sources.