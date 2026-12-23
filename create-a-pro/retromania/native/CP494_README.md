# CP494 — Exact Golden Master ABI bridge and native live-trace audit

## Engineering milestone

A new opt-in, read-only *live eng_state boundary* is implemented in
`swfrm_live_engine_bridge.[ch]`. It binds four explicitly identified RetroMania
source actors to unique, currently active **native `eng_obj` slots**, validates
native `wrestler` IDs and scene safety, then schedules the source sidecar through
CP493's exact rational clock. Events are returned by **native slot**; source
health deltas are represented as *proposed* diagnostic effects only.

The bridge reads two successive snapshots from the original Golden Master
`eng_state` ABI. It never mutates any `eng_obj` fields, including `hp`, `dmg`,
`state`, `frame` or `inputs`. No event can trigger a real 1991 match result. It
refuses inactive/changed wrestlers, duplicated bindings, suspicious clocks,
Rumble phases and non-ring scenes. All sidecar, output frame and event commits
are transactional; even a failure after source clock advancement but before
source-to-native event binding leaves all caller-visible outputs unchanged.

### Evidence: actual original native engine

The user-supplied CP125 Golden Master was extracted read-only into an isolated
private copy. Its **actual unmodified `wfengine` executable** was executed with
`WF_TRACE=0xf ./wfengine --selftest --frames 120`. It produced:

- Native selftest digest: `61134fea4215d375`.
- Exactly 120 sequential native update frames, 480 four-wrestler state records.
- 22 native state changes and 31 animation-frame changes.

The `validate_live_trace.py` helper independently parsed the original native
trace output, **not synthetic event records**. This is evidence of the actual
native engine's frame stream, but it does not certify donor move mapping.

The **private local** Clang/ASan/UBSan build of the new bridge uses the
*real original* Golden Master `native/src/engine.h`, `rules.def` and `bus.h`.
A separate public GitHub CI build uses a small labeled test-only header
projection because the original protected source header is not committed.
Do not mistake the CI fixture for native binary ABI validation.

### What was tested

Four explicitly bound actor slots, a 100-frame native-clock sidecar run (104
source steps), two contact events on one native frame (source steps 22 and 23),
slot-specific event dispatch and damage proposals, original health never
modified, source/engine ID mismatch refusal, rumble-phase refusal, rejected
non-opt-in init, and late event mapping failure leaving output untouched.
Synthetic placeholder art and artificial timing/damage were used. The actual
original engine was also exercised independently and its four-slot trace
verified; it was **not connected to the sidecar in one running binary**.

### Important remaining gates

This is a new **native-state-bound integration layer**, not yet an installed
`eng_update()` production hook. Connecting the real native update callback to
this sidecar needs a separate explicit opt-in `eng_update` dispatcher adapter,
real source artwork and authenticated gameplay contact and damage metadata.
No automatic donor move certification or stock fallback occurs.

Protected Golden Master / CP380 / Royal Rumble assets and code unchanged.

### CP125 native ABI fingerprint (private full-header build)
The original Golden Master header was locally inspected and compiled with
`-DSWFRM_REQUIRE_GOLDEN_ABI=1`. Its exact native C measurements are:
`sizeof(eng_state)=4568`, `sizeof(eng_obj)=296`,
`offsetof(eng_state,obj)=36`, `scene=24`, `rumble_phase=4052`,
`offsetof(eng_obj,wrestler)=4`, `hp=90`, `state=32`, `frame=36`.
Any layout drift now causes a **compile-time failure** on private actual-engine
builds; public CI deliberately uses a test-only fixture without this macro.
