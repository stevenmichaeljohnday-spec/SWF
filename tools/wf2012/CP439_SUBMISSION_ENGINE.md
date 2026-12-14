# CP439 — deterministic native submission mechanics foundation

## Implemented

`wf_submission.c/.h` is a source-neutral, small C11 gameplay state machine for sustained two-actor submissions. An explicit identity/move pairing starts a hold, attacker pressure accumulates deterministically against a caller-provided tap threshold, and defender effort reduces it. Pressure reaching the threshold produces `WF_SUB_TAPPED`; a completed escape produces `WF_SUB_ESCAPED`. Explicit referee/player events produce `WF_SUB_ROPE_BREAK`, `WF_SUB_RELEASED`, `WF_SUB_ESCAPED` or `WF_SUB_TAPPED`. A canceled paired state exits as `WF_SUB_RELEASED`. Backwards frame timestamps and conflicting starts are rejected. An extreme 64-bit frame delta cannot overflow score calculations.

This is **real compiled mechanics code**, not an animation placeholder. It is intentionally not yet active in a full native match: the 1991 referee, collision, button, damage, paired sprite and match-resolution adapters still need validated integration. This module makes no claims about the as-yet unverified RetroMania Sharpshooter artwork or original game's exact submission timing/escape formula.

The move identifier is supplied explicitly by the host; **no WrestleFest 2012 status ID or RetroMania asset identifier is assumed to mean a native 1991 move**. Tuning (`tap_threshold`, `pressure_per_tick`, `escape_per_tick`) is test-only provisional balancing data, not derived from a donor. No original assets, binaries or ROMs are included.

## Verification

```sh
clang -std=c11 -O1 -g -Wall -Wextra -Werror -pedantic \
  -fsanitize=address,undefined -fno-omit-frame-pointer \
  tools/wf2012/wf_submission.c tools/wf2012/test_submission.c -o /tmp/cp439-submission
/tmp/cp439-submission
clang -std=c11 -O1 -S -emit-llvm tools/wf2012/wf_submission.c -o /tmp/cp439-submission.ll
```

Checks include pressure/defence interaction, referee rope break, cancellation, instant tap and escape, invalid identity and move ID, duplicate start, backwards time, idempotent zero elapsed tick, long-delta overflow and threshold edge cases. `.github/workflows/cp439-submissions.yml` provides repeatable strict compiler and LLVM IR testing.

## Honest remaining work

1. Attach strictly opt-in adapter after mapping one *verified* native submission move and hold state (no guessed ID).
2. Wire input/control, collision and referee rope-break events to actual native engine state; ensure independent simultaneous pairs and tag interference rules.
3. Bind only verified RetroMania/Superstars/2012 source poses with identity+role+move gating, and actual measured animation/impact/recovery.
4. Visually verify complete match gameplay, including tap, escape, rope break and every actor-specific animation. Do not claim this module is a completed Sharpshooter port until then.

Protected Golden Master, CP380 Arcade Master and Royal Rumble remain untouched. Planning baseline 70% unchanged; no gameplay sign-off or screenshot is claimed.
