# CP467 — Atomic 2012 paired-frame compositor, real donor art verification
14 December 2026. Parent: CP466, GitHub PR #37.

## What was actually engineered
`cp467_pair_composite.[ch]` is a new optional, non-mutating native C11 source-pair drawing API. It gates both participants through the CP466 SHA256-backed identity pair validator and the real CP443 source-animation runtime; it then requires both original source sprites to preflight through the pre-existing CP444 `wf_sc_probe` libpng compositor before any actual draw. Once vetted, the two `wf_sc_draw` operations occur on a scratch framebuffer and are committed **atomically** only when both succeed and return the expected original sprite keys and dimensions. Painter order, source-facing horizontal flip and screen anchors are supplied explicitly, never invented from unrelated WF1991 combat states. On failure both caller result and framebuffer are unmodified.

This eliminates partial-actor rendering failures and extends CP466's abstract source-frame selection to an executable binary sprite compositing path. The existing C11/libpng compositor is **reused** rather than rewritten. There is no animation timing, damage, move table rewrite, native game object substitution, Royal Rumble edit or gameplay certification.

## Genuine visual review from user original file
Original `Randy Savage(1).zip` (608 original `.sst` members) was inspected with the already established original SST palette decoder. Four ORIGINAL donor art poses (`idle.sst`, `punch_a.sst`, `punch_b.sst`, `punch_c.sst`) were decoded and converted at 41% nearest-neighbour only, no generative changes or retouch. The source-only pose review JPG and original SST SHA256 manifest live under `private_review/`. It is **not** a pair-confirmed sequence, not an actual in-game screenshot, and not a certified source frame-timing trace.

## Validation
- Local strict Clang 17 -O2 C11 `-Wall -Wextra -Werror -pedantic`: PASS, with temporary private test shims for CP443 and CP444 public interfaces. ASan/UBSan PASS; LLVM IR generated. Stub-based local smoke does **not** certify the real compositing function.
- GitHub Actions `cp467-pair-composite.yml` compiles and tests the actual original CP443 `wf_source_anim_runtime.c` and CP444 `wf_source_compositor.c` with libpng, using a fully synthetic copyright-free PNG fixture. Outputs native paired composite screenshot `cp467-real-compositor-synthetic-art.ppm` as CI artifact.
- GitHub Ghidra 12.2 headless analyses the compiled CP467+CP466+CP444 native C binary and must identify `swf467_composite_pair`, `wf_sc_draw`, `wf_sc_probe`, `wf_sa_pair_at`, and existing independent identity linking; Ghidra does **not** analyse commercial original game ROM/ELF.
- **Remote CI status must be read back before any PASS claim.**

## Remaining blockers
The exact full original CP443 2012 `SWF43ANI` runtime bank and 23,339 derived sprite PNG files are **not bundled in CP466** and cannot be reconstructed from this checkpoint. The earlier CP444 checkpoint documents native match lab integration, but this turn did not run the native 1991 match or original 2012 paired frames. Real opponent-specific SST image pairing, in-ring anchor calibration, source-correct cadence and active native battle certification remain open.

## Protections and baseline
No changes to Golden Master CP125, CP380 Arcade Master, Royal Rumble, protected game engine or donor sprites. All public GitHub code is authored original C/Python and contains no original commercial sprite data. CP466 remains the parent checkpoint in the consolidated delivery. Overall provisional completion remains 76%; do not inflate the completion estimate for a structural sprite renderer gate.
