# CP440 — simultaneous submissions and cross-library evidence barrier

Branch: PR #37 `cp381-create-a-pro`. Baseline: CP439 commit `c17d71a2e89a8fdcb398a836bd32465226e1a333`. Overall project baseline 70%, unchanged.

## Engineering completed

- `wf_submission_pool.[ch]`: source-neutral deterministic multi-actor submission coordinator, up to 16 disjoint holds, actor-conflict rejection, independently updated hold/defence/rope/escape/tap states, actor-invalidated release, and generation-safe session reuse. This is real C11 mechanics, not native match integration.
- `wf_reference_gate.[ch]`: source provenance registry that refuses to promote a discovered symbol or sprite into an engine move without explicit semantic crosswalk, measured original behaviour, actual native test and visual signoff.
- The seven example source entries are evidence-backed: genuine 1989 Hogan/André source artwork and prior native visual tests (CP436); 2012 recovered paired backbreaker role frames (CP420); RetroMania GameMaker named kickout, Cobra Clutch grapple, cage climb, and Irish-whip reversal symbols (CP419). All seven are intentionally unbound to native move IDs.
- No assertion that the Sharpshooter's original RetroMania poses/timing are decompiled or natively integrated. User has identified prospective source mechanics; exact asset evidence and mapping remain pending.

## Verification

Local Clang C11 -Wall -Wextra -Werror -pedantic with ASan/UBSan passed for three binaries (CP439 regression, new CP440 pool, new CP440 source-gate). LLVM emitted the actual pool and reference-gate functions. CP440 automated CI configuration is included; success is pending GitHub workflow confirmation.

Tests exercise independent simultaneous pairs, 16-pair saturation, conflicting actor rejection, stale-handle protection, cancellation on invalidation, independent tap/rope transitions, source provenance distinction and nonpromotion from symbol-only evidence.

## Still outstanding

These source modules do not alter match rendering or playable wrestler behaviour. Full native-game integration, 1991 match referee events, game input mapping, retro source-animation timing, multi-actor screenshots and victory/escape verification remain mandatory. Native 2012 execution still blocked at genuine GLES2 functions after CP438 startup breakthrough; Superstars 1989 still lacks many complete actor pose sequences.

No change to Golden Master, CP380 Arcade Master, Royal Rumble, source originals or protected engine.

Next: integrate the pool behind an isolated native test gate and couple only evidence-certified source art and move IDs, then perform full native visual verification. Continue 1989 animation recovery, 2012 GLES2 / Ghidra reconstruction, and RetroMania resource mechanics in parallel.
