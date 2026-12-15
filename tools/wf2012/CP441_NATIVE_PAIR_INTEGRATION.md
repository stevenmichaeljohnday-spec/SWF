# CP441 — Genuine native WrestleFest paired submission-cue integration

Date: 2026-12-14. Parent: CP440, commit a3af29bfca64d217eba4066728f564048683c1ff.

## Completed engineering

The actual 1991 native game has CF_SUB_HOLDER and CF_SUB_VICTIM cues, grappling partner links, ST_MOVE/ST_HOLD/ST_HELD states, wrestler identities, and move states. CP441 adds a read-only observer and a real native eng_state adapter. It verifies reciprocal paired actors, catches identity/move changes, rejects overlapping actors and pin cues, and releases observed sessions when an actor or pairing becomes invalid. It does not infer a tap-out, rope break, damage, movement or victory from ambiguous cues.

Files: wf_native_pair_observer.c/h; wf_native_pair_engine_adapter.c/h; synthetic tests for concurrency/identity resets and actual engine-field adaptation; fixtures_cp441/engine.h; cp441_attach_native_probe.py; VerifyCP441NativePair.java; cp441-native-pair.yml.

The scratch-only patch is applied after the genuine eng_hit_bookkeep(st) native gameplay pass in core.c and is enabled only with BOTH WF2012_LAB_ENABLE=1 and WF_NATIVE_SUB_PROBE=1. The script refuses to alter any source outside /mnt/data/CP441_scratch or without an explicit CP441_SCRATCH_ONLY marker. Original ZIP archives, Golden Master and Royal Rumble remain untouched.

## Real native engine results (not synthetic, not image generation)

The complete user-provided CP380 native engine was rebuilt from a scratch reconstruction using Clang. The original and observer-enabled 240-frame normal-match RGB PPM files were byte-identical (SHA256 d8c9345e47753c3b7593ae7f0c8e7eb234c364b36070848ca2bc713b51fb7a9a). The original and observer-enabled 2400-frame CPU match frames were also byte-identical (SHA256 7ee4e33943d2a64e98551a833b0bf35865e5b51f33fa85d1a81e7f0574051d0c). Original native 1200-frame selftest digest remained 74c7ed06cbd31352. Rumble source SHA256 remained 1e2ac845407f8e4fc599606718e10604d57b3181bb251ef8e9352d5c02a7f91f. Native 320x240 gameplay screenshots were visually inspected, with no synthetic graphics.

Important limitation: no qualifying real in-match submission event was observed in 2400 CPU frames, 880 WarGames frames, or 2200 fuzz frames. CP441 verifies actual native integration and passive parity, NOT genuine new submission gameplay or a completed Sharpshooter.

## Cross-source continuation

1989 Superstars: actual native original-palette Hogan and Andre rendering achieved in CP436; missing complete source pose sequences remain.
2012: all 38 recovered wrestlers retained at 41% source scale; ARM runtime still blocked by genuine GLES2 as documented in CP438.
RetroMania: original recovered resource atlas and named kickout, submission, reversal, cage symbols retained; exact Sharpshooter choreography and gameplay parameters are still unverified. No unsupported cross-game move ID assignment was made.

## Next

1. Establish an observed, independent genuine native submission begin/end in an input-driven match; review the native state transitions empirically.
2. Attach CP440's submission pool only after a verified move ID and original cue semantics are established.
3. Recover source-verified Sharpshooter paired poses and timing, then render actual native wrestler-specific execution and test tap, escape, rope and result handling.
4. Continue Savage, Hogan, Andre and Ax test roster architecture with all protected reference builds untouched.

Planning completion baseline: provisional 70% (unchanged); no newly playable submission wrestler or match type certified.
