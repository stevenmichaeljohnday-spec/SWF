# CP433 — Real CP380 engine paired-action verification

Date: 2026-12-14. Baseline CP432 GitHub branch commit 9c8dab2175932728043aa04adabedca5703f4648.

## Independently verified full-native experiment

An isolated scratch reconstruction of the six protected CP380 Arcade Master archives (3,125 files) was built using Clang 17 as an actual native SDL2 WrestleFest executable. No original source archive was modified.

Original engine run: WF_WARGAMES=1 WF_WG_10=1 WF_WG_FAST=1 WF_WARGAMES_CPU=1 WF_SEATED=1 WF_TRACE=0x3ff ./wfengine --headless --drive idle --frames 880 --shot baseline_880.ppm

Instrumented identical run: add WF_NATIVE_PAIR_AUDIT=1. In the cloned core.c, include wf_native_pair_audit.h and call wf_native_pair_audit_tick(st) before eng_hit_bookkeep(st). The scratch Rumble source remained unchanged with SHA256 1e2ac845407f8e4fc599606718e10604d57b3181bb251ef8e9352d5c02a7f91f.

## Actual measured native results

- 880 native WarGames frames, no scripted move/HP/result injection.
- Exactly 8,800 / 8,800 native per-object trace lines identical before/after; coordinates, state, moves, HP, reactions, grapple partners and sprite words preserved.
- Final 320x240 source P6 raster frames byte-identical. SHA256 bedb1e0ef9cd0a98f0a748cacb708abe0b0b9c74b141b955b14604640a70b899.
- Observer recorded 257 frames with at least two disjoint concurrent native paired-action events; earliest frame 330, maximum three independent paired-action groups.
- Screenshot at frame 331 is a real native engine WarGames frame, not synthetic artwork or AI reconstruction.

## Source and verification

- wf_native_pair_audit.c/h: read-only actual eng_state paired event scanner, role and move observations, without input, rendering or mechanics changes.
- cp433_attach_native_probe.py: refuses to patch a source tree without explicit CP433_SCRATCH_ONLY marker; original archive/Rumble never modified.
- cp433_compare_native.py: verifies exact state trace and frame byte identity, rejects forged overlapping actor pairs and malformed events.
- test_native_pair_audit.c and test_cp433_native_evidence.py: test fixtures distinct from actual native match evidence.
- Dedicated Clang/LLVM and Ghidra CI validates source and compiled binary. The genuine full engine and user-provided source graphics are not distributed on GitHub.

## Nonclaims and protected modules

This certifies genuine native 1991 WarGames paired-action concurrency and passive instrumentation parity; it does not certify recovered 2012 donor artwork, independent wrestler-specific source animations, 2012 kickouts/timing, native four-player 2012 art integration, or completed genuine mixed-source matches. CP432 remains an opt-in laboratory bridge.

Golden Master, CP380 archives, Royal Rumble and main branch unchanged. Overall project progress remains 70% pending native donor-art gameplay acceptance.
