# CP491 — four-actor native match coordinator (engineering WIP)

Extends the CP490 evidence-gated independent paired-actor session to a shared
four-wrestler native stage clock. Supports **two concurrent two-wrestler
sessions**, prevents a wrestler's slot from overlapping with another action,
keeps independent frame lengths, preserves actor-specific source sprites and
geometry, routes contact/release/recovery as typed per-match events, and
releases occupied slots when an action completes.

The **whole stage tick is transactional**: the next four-actor frame is
rendered into scratch memory first; if frame lookup, original sheet decoding,
geometry validation or native compositor fails, the match clock, both action
states and every caller output are unchanged. After success the coordinator
commits both participant animation advances together and returns one event
batch for the game engine to consume. No combat effects are applied here.

`test_swfrm_match_coordinator.c` uses **synthetic colored sprites, geometry and
synthetic reviewer flags** solely to test independent clocks, two simultaneous
actions, conflicting action rejection, atomic failure, one-shot typed events,
retained frame ordinals, and slot reuse. These are not original RetroMania
combat captures or licensed donor artwork.

Compile with Clang strict warnings, ASan/UBSan, generate LLVM IR; Ghidra remote
verifies relevant entrypoints in the resulting compiled native ELF. In all
cases an authenticated move still requires independently verified runtime
contact timing, original source evidence, move-library bindings and approved
geometry before it can be used in production gameplay.

**Not yet connected:** production match dispatcher, combat damage, physical
hitboxes, collision, knockdown/recovery mechanics or original runtime
`image_speed` overrides. No gameplay-certified RetroMania move is claimed.

The Golden Master, CP380 Arcade Master, Royal Rumble and approved historical
art/geometry remain untouched. No private donor image sheets or original CODE
bytecode are part of this GitHub change.
