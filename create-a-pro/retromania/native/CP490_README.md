# CP490: independent paired native session engine

This implementation removes the implicit same-duration constraint from a **new**
authenticated paired-session pathway. It does **not** relax the existing CP486
legacy validator, which remains untouched, or certify any unreviewed RetroMania
candidate as a gameplay move.

New native components:
- `swfrm_pair_session.[ch]`: two independent actor clocks at one game-step rate;
  reviewed contact/release frame anchors, explicit optional terminal holds,
  deterministic one-shot impact/release/recovery signals.
- `swfrm_pair_session_render_next`: transactional bridge to the actual native
  stage compositor. This is a visual diagnostic bridge, **not** connection to
  the production match dispatcher.
- `test_swfrm_pair_session.c`: synthetic unequal-duration actors; refusal gates;
  exactly-once events; atomic failure for the real stage render pathway.
- GitHub CI: strict Clang, ASan/UBSan, LLVM IR checks, and pinned Ghidra 12.2
  symbol inspection on the compiled ELF.

**Evidence boundaries:** Synthesized timing and approvals in fixtures prove
mechanical behaviour only. Original resource defaults do not establish in-match
image_speed overrides, contact landmarks, native damage/hitboxes or verified
interactions. The 4,032 proposed associations remain candidate-only and never
automatically become permitted runtime sessions.

**Protected:** Golden Master, CP380 Arcade Master, Royal Rumble and approved
source geometry/artwork unchanged.
