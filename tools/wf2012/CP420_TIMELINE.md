# CP420 — Wrestler-aware universal paired animation timeline

Date: 2026-12-13. Source continuation of CP419 and CP418 on PR #37.

## Engineering implemented
- New engine-neutral `wf_pair_timeline.[ch]` holds a validated native phase clock, actor-keyed source pose clips, independent role selection, 41% signed x offsets, opt-in hold-start delay and an optional source-step quantizer.
- `wf2012_pair_live.c` now delegates every opted-in native backbreaker pose to that timing module. The existing 1991 native move 0x2c performs input, collision, damage, impact and recovery; this adapter only selects source 2012 render poses.
- Clip lookup keys BOTH wrestler slot and paired role, rejects duplicates, and never silently supplies another identity's missing clip.
- Source-step quantization preserves the prior CP418 14-step action / 12-step victim floor mapping, rather than introducing silent timing drift.
- The live bridge retains the 2012 role availability mask, opt-in flags, recipient reaction handoff and Royal Rumble exclusion.
- Universal module test covers invalid/duplicate clips, null outputs, malformed clocks, source offsets (including negative), endpoint bounds, independent hold durations and **every source phase countdown pose** versus CP418.
- `cp420-timeline.yml` adds strict Clang/LLVM ASan/UBSan and source-checkpoint artifact generation. `ghidra.yml` imports the Clang-built paired adapter and `VerifyCP420Timeline.java` checks required compiled function symbols.

## Local evidence
- Strict Clang C11 -Wall -Wextra -Werror -pedantic with AddressSanitizer and UndefinedBehaviorSanitizer passed for generic timeline and synthetic live bridge.
- LLVM IR emitted from `wf_pair_timeline.c`; source evidence can be regenerated using the CI workflow.
- GitHub Actions and headless Ghidra verification are separately reportable; a local Clang pass does not imply CI success.

## Limits: do not overstate
- The timing values are still the observed native 1991 backbreaker phase durations (9,9,13,21,13,20). Genuine 2012 per-wrestler action timings remain unverified and are not invented.
- Individual wrestlers are independently **addressable** through a keyed clip interface; the current backbreaker actor tracks still share the same provisional source-ordinal schedule.
- No new combat move, authentic independent damage/impact/recovery mechanics or new roster characters are certified at CP420.
- No real full native-game framebuffer test or gameplay visual signoff has been performed in this CP420 work; the change is source/CI-ready laboratory engineering.
- There were NO changes to Royal Rumble, Golden Master or CP380 Arcade Master. The standalone actor timing library has no side effects and is not globally enabled.

## Next
1. Certify GitHub CI and Ghidra run; verify complete native scratch-build linkage using the new module.
2. Measure real source sprite temporal alignment and contact anchors, populate actor profiles only where observed.
3. Extend generic scheduling beyond 0x2c using separately validated move/event IDs and actor availability; replace reliance on stock combat only with independently verified native handlers.
4. Produce real gameplay capture and deterministic baseline before moving the overall project percentage.

Overall project planning baseline **70%**, unchanged: an engineering refactor is not playable content certification.
