# CP496 — actual native combat-event recovery

Built on CP495's verified opt-in real eng_update observation boundary,
NOT on unreviewed sprite-name candidate move lists.

New swfrm_native_combat_tap.[ch] extracts explicit before/after field
changes from real eng_state and eng_obj: native active identity, wrestler ID,
state, move, reaction, health, pending damage, grapple partner, opponent,
pin, elimination and result. CSV is observational only; it never modifies
native health or rules and cannot infer RetroMania donor move causation.

Private isolated Golden Master evidence, Clang + original header with
SWFRM_REQUIRE_GOLDEN_ABI compile-time structure checks:
- 12,000 native updates; 1,483 recorded changes.
- 1,197 state changes; 103 move changes; 54 reaction changes; 100 grapple
  changes; 19 actual health changes; six pending-damage changes; four opponent
  changes.
- Original self-test frame digest identical with and without tap.
- Independent WF_TRACE field comparison: 1,465 matching per-wrestler deltas
  across 48,000 trace records; **zero differences**. The existing trace only
  exposes low bytes of native move/reaction IDs, so the comparator masks those.
- Clang strict compilation, AddressSanitizer, UBSan and LLVM IR verified.
- Original CP125 eng_state / eng_obj sizes and relevant offsets enforced.

Public GitHub CI uses a **test-only** header projection to build and run native
tests and checksum-pinned Ghidra compiled-ELF symbol inspections. The original
Golden Master source and proprietary graphics remain private. The user-owned
checkpoint ZIP carries the actual 12,000-frame CSV and 48,000-row trace.

Usage against a user-owned private CP495 source copy:

python3 cp496_apply_event_tap.py --cp495-native /path/to/native \
  --output-native /path/to/new-native

Rebuild the new native tree. Then:
SWFRM_NATIVE_EVENTS=/tmp/native.csv ./wfengine --selftest --frames 12000
WF_TRACE=15 SWFRM_NATIVE_EVENTS=/tmp/native.csv \
  ./wfengine --selftest --frames 12000 2>/tmp/native.log
python3 cp496_verify_events.py /tmp/native.csv /tmp/native.log

Original native execution is authoritative. This tap is independent of
GameMaker source animation timing and **does not certify gameplay for any
RetroMania-derived action**. Golden Master, CP380, Royal Rumble and approved
artwork are unchanged.
