# CP432 — concurrent action-driven 2012 paired source-art bridge

Base: verified CP431 commit 4f19a1aed11edad4a0bc0bcad3f49b2ebd5a08f1.
Planning baseline: 70%.

## Fix to a real existing limitation
CP418 wf2012_pair_live.c held a singleton pair_live session, so one arena
could display at most one attacker/recipient source-art sequence at a time.
CP432 replaces that singleton with independently tracked sessions indexed
by native attacker object (bounded by ENG_MAX_OBJS). Its observe pass
invalidates stale sessions before discovery, prevents multiple live pairs
from simultaneously claiming the same native object, and preserves each
attacker's actual native move state, object indices, identity, countdown,
impact/release, sprite anchor and opt-in lab gate.

The native partner-pointer consistency is also checked during liveness.
If an attacker changes its native victim, the stale source-art association
is invalidated instead of accidentally drawing against an unrelated actor.
Royal Rumble exclusion and lab opt-out reset **all** sessions. Other native
combat code, move timing and original HP/damage/physics are not modified.

## Tests
New C11 regression test covers two parallel live native move signals in
the synthetic engine state fixture, no duplicate recipient ownership,
unrelated pair release, stale partner pointers, relatching, nonparticipating
actors, Rumble exclusion, and lab opt-out. It also asserts observation
never mutates the native eng_state input. The existing CP418 regression
runs against the same updated code. Compile with Clang strict warnings,
ASan/UBSan and LLVM IR generation. Ghidra 12.2 headless inspects and
decompiles the native bridge functions.

This is an **opt-in existing laboratory integration bridge**, not a new
verified original 2012 mechanical implementation. Existing generic source
pose indices 640–652 remain provisional and MUST NOT be described as
independently wrestler-owned complete animations. No native match screenshot
or real four-player visual integration is certified by the fixture tests.
Actual source art, unique moves, native match rendering and original 2012
timing verification remain separate acceptance requirements.

No Golden Master, CP380 Arcade Master, Rumble files, or default branch
have been changed. The repo change is confined to tools/wf2012 and
a new CI workflow.
