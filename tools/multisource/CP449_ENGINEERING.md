# CP449 — authentic paired-source animation timelines (14 Dec 2026)

## Source and baseline
- Building on CP448. Overall 70% remains provisional, not increased by source-only results.
- Protected Golden Master, CP380 Arcade Master and Royal Rumble are unchanged; PR #37 remains draft and unmerged.
- Source: CP443 original WF2012 animation binary (38 actors, 269 animations; SHA256 `9c0435a1a69610e26db13cf7210fdda69cbbb8d40178eb9d21bc938af10ff548`).
- Complete CP449 ZIP including Clang/libpng visual evidence, precise source frame subset, local tests and previous CP448 checkpoint:
  https://drive.google.com/file/d/1CqSGFUMKAUchyi6OFgxaIvOWbnOHHUIt/view

## New source modules
- `cp449_pair_bridge.[ch]`: consumes existing CP443 `wf_source_anim_runtime` without any guessed native move IDs; builds genuine source attacker/victim animation pairs.
- Strict reciprocal source-opponent validation; unequal animation lengths use normalized nearest-source-frame sampling, preserving both first and last original frames. Missing/placeholder source sprites reject.
- `swf_pair_preview_poses` maps CP443 41%-scale offsets through CP448 immutable character geometry, preserving canonical alignment across poses.
- `swf_pair_native_gate` requires explicit separate native event identity and three caller-supplied verification flags. This is a mechanical API precondition **not itself evidence of gameplay/visual acceptance**.
- Synthetic test runs in GitHub CI without distributing donor binary/art. The full original-source test and Clang/libpng native C contact-sheet generator are provided in the Drive checkpoint.

## Authenticated CP443 source-data audit
- 187 in-range source-opponent relations: 159 reciprocal, 28 nonreciprocal; 69 in-range relations have differing frame counts.
- Across each shared clip and 38 actors paired with the next actor: 6,042 reciprocal actor/animation candidates; **1,816** fully drawable across the complete paired sequence. These are *actor/clip samples*, not distinct native moves.
- Local optimized Clang, Clang ASan/UBSan, and LLVM IR PASS; GitHub CI workflow added and remote result should be checked separately.

## Mandatory pixel review
Native C/libpng original-source filmstrip of `Randy Savage` original clip 63 `Atomic Drop` (12 frames) paired with `Jake the Snake` clip 64 `Atomic Dropped` (9 frames). Exactly original 2012 41% donor sprites, no AI regeneration or artwork manipulation. Native raster output SHA256 PPM `036a946035d8e4e9ede5c21102f2c6b33febc92bc11a7e907b72362b31771979`.
PNG SHA256 `3b6c0fc543100f0aa441a09d758d87cb30f0774df91d2708e8492ee5d99e6892`.

**Important limitation:** Visual review confirms source sprites and timeline advance but the actors do NOT yet maintain authentic throw-contact positional alignment across every frame. In-match native impact, collision and victim reactions are not certified. Do not promote this sequence to released gameplay.

## CP450 direction
1. Character-independent per-frame grapple anchor solver and measured contact-gap diagnostics, with explicit approval before combat linkage.
2. Verify source-to-native move IDs and real impact timings (not source names or invented frame schedules).
3. Apply approved WrestleFest 2012 Savage artistic treatment to an entire authentic source sequence, not merely one pose.
4. Compare native match footage and immutable Golden Master/CP380 baselines. Do not modify Royal Rumble.
