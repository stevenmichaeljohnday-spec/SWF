# CP493 — Source clock to protected native WrestleFest clock (engineering WIP)

### Production integration defect addressed

The original 1991 native WrestleFest engine runs at exactly
`7,000,000 / (448 × 272)` updates per second (~57.444 Hz), as defined in the
protected Golden Master `native/src/engine.h` (`ENG_REFRESH_HZ` and
`ENG_FRAME_NS`). RetroMania's original GameMaker runtime base is **60 steps/s**
(CP488). A naïve one-donor-step-per-native-frame mapping would drift and miss
or mis-time contact/release/recovery events. The first two-source-step native
frame occurs at native step **22** and covers donor source steps **22 and 23**.

### Implementation

`swfrm_engine_clock.[ch]` is a standalone, opt-in integration layer above
CP492's transactional effect runtime. It uses exact unsigned 64-bit rational
arithmetic, with a `7,000,000` denominator and `60 × 448 × 272` numerator:

- Runs exactly one or two donor steps per engine frame, with no floating point
  and no cumulative drift.
- Copies all original source-step events (contact, release, recovery) into a
  bounded chronological frame batch, so two contacts falling in the same
  native tick are **both** delivered to consumers.
- Calls the already verified CP492 source-to-effect dispatcher for each donor
  step and returns a single native-ready event batch and final RGBA frame.
- Commits clock, source combat state, diagnostics, frame bytes and event output
  *atomically* only when every donor step has succeeded.
- Validates exact clock remainder/state consistency at every invocation;
  corrupted save-state clocks and out-of-range timelines fail closed.

### Regression proof

`test_swfrm_engine_clock.c` uses **four synthetic actors**, two simultaneous
paired actions, deliberately synthetic move authority and damage values. Over
100 native engine frames it executes 104 donor steps. Two contacts at donor
steps 22 and 23 are emitted in the **same native tick**, one for each action,
and health is adjusted once for each. A deliberately saturated impact counter
makes the second source-step fail and proves rollback of the first contact,
including all user-visible outputs. A missing PNG verifies render rollback.
Stale/forged clock inputs are refused. Strict Clang optimization, ASan/UBSan,
LLVM IR signature validation and actual compiled-ELF Ghidra symbol analysis
form the new remote CI workflow.

### Explicit limits

This addresses **clock and event loss across two runtime frame rates**; it
is *not* connected yet to the original `eng_update` dispatcher or native
`eng_state`/`eng_obj` health updates. Rendered actors and damage in tests
are synthetic. The 60 FPS source base is authenticated; **effective
move-specific GameMaker `image_speed` overrides remain unverified**. No new
RetroMania move is declared gameplay certified. Frame-accurate dispatch
is required before interfacing the real native hit/physics/rules pipeline.

Golden Master, CP380 Arcade Master, Royal Rumble and approved source artwork
and geometry were used read-only and remain unmodified.
