# CP421 — Five-source unity boundary (engineering checkpoint)

Date: 2026-12-13. Continues CP420; branch `cp381-create-a-pro`, PR #37.

## Implementation
- Source provenance enum covers original WWF WrestleFest 1991, WWF Superstars 1989, Basic Fun, WrestleFest 2012, and RetroMania. These are artwork/animation references, **not five alternate gameplay engines**.
- `wf_source_unity.[ch]` resolves exact `(wrestler slot, native move, role)` bindings; validates duplicate identities, source IDs, scale, and source frame ranges before the CP420 timeline consumes a pose. Missing mapping fails closed, no unrelated wrestler artwork substituted.
- The 1991 baseline uses 100% native units; 2012 import is fixed at the project-verified 41% scale. **Other three source scales are intentionally NOT claimed as calibrated.** They require explicit per-binding measurements before production use.
- The opt-in CP418/420 backbreaker compositor now uses this shared binding boundary to select 2012 artwork while leaving 1991 state, hitboxes, damage, recovery, and Royal Rumble untouched. Existing 0x2C duration and positional offset remain provisional and unchanged.
- Explicit evidence bits distinguish pose identification, geometry verification, and timing verification. A clip is not production-certified until all three are substantiated.
- Fixture tests model five different donor identifiers and test rejection of bogus source scales for 1991/2012, duplicate wrestler/move/role, wrong actor, wrong role, nonexistent move, and out-of-range poses. Synthetic scales for Superstars, Basic Fun, and RetroMania **are not real asset measurements**.

## Evidence and limits
- Focused Clang C11 -Wall -Wextra -Werror -pedantic, ASan/UBSan, CP420 role-pose, and LLVM IR tests should pass locally and on GitHub Actions.
- Recovered CP380 six-part archive reconstructed *in an isolated scratch directory* with read-only Golden Master gfx/base .pak assets. Clang full native CP380 build succeeded and native 1,200-frame selftest returned expected `74c7ed06cbd31352`. This is a baseline-only reproduction, **not a CP421 full integration / visual capture**.
- GitHub Ghidra validates existence of compiled CP421 source-unity adapter symbols; it does not measure donor animation timings or certify native collision geometry.
- The current CP421 2012 live backbreaker remains gated to lab; pose/collision authenticity, cross-library four-character gameplay, and full native on-screen signoff remain outstanding.
- No Golden Master or CP380 protected archive changes. No `src/rumble.c` edits.
- Overall planning baseline remains **70%**, pending actual playable feature/visual certification.

## Next
1. Use recovered baseline native code for isolated builds of CP421 bridge and real visual capture.
2. Measure each new donor's actual art scale, contact points and movement cadence, add only evidenced bindings.
3. Expand beyond one backbreaker by verified native event/move mapping, without mixing donor physics.
4. Prove first mixed-source match: matched positions, impacts and collision, then advance Wrestler Factory.
