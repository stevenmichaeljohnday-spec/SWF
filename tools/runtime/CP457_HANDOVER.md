# CP457 — Superstars live-capture integrity and emulator restoration follow-through

Date: 14 December 2026. CP456 baseline. Project completion remains 70% provisional.

## Current critical blockers (verified)
- Original MAME 0.242 executable in user supplied Debian package still cannot load in this Debian 13 container: seven missing old shared libraries. DNS resolution for Debian mirrors fails here. No successful original emulator launch.
- CP456 GitHub Actions runtime restoration workflows have jobs in `queued` status with no runner assignment at latest check. This is an observed scheduler state, not evidence of a software test passing or failing; root cause not established.
- Ghidra executable is absent locally. Remote workflow prepared for Ghidra 12.2 / Java 25 has not completed. No Ghidra analysis is certified.

## New code delivered
- `cp457_capture_certifier.py` makes the CP455 raw-frame format into a strict, standalone, fail-closed source audit: exact authenticated Basic Fun ROM SHA-256, ZIP CRC checks of the 14 original ROM members, ROM chip length/hash inventory, exact sprite RAM length (1024) and backing palette RAM length (768), monotonic timestamp and contiguous frame index checks, raw source snapshot digests, immutable input, fail-closed filenames and symlink checks, sprite-state change counts and palette-state changes.
- A fixed error in an initial enable-state diagnostic: the sprite enable bit is bit zero of word 1 (second **16-bit word**) and must be read at byte offset +3 in the 10-byte big-endian sprite record, not byte +2. This matches `wf1989_sprite_assembly` and the CP455 native delta code.
- Outputs explicitly say `original_mame_run_certified=false`, `source_sprite_pose_certified=false`, `artistically_approved_treatment_d=false`, and `independent_gameplay_certified=false` regardless of fixture contents. Hash checks alone cannot distinguish real gameplay from a fabricated fixture.
- `test_cp457_capture_certifier.py` includes nine unprivileged synthetic regression checks (run in GitHub CI), plus an optional direct read-only 14-member audit against the locally mounted authentic user-owned Basic Fun source. Private ROM bits are NOT included in the GitHub tree.
- `.github/workflows/cp457-capture-integrity.yml` runs Python regression suite and the existing native CP455 frame-delta test under optimized Clang and ASan/UBSan, emits LLVM IR, and keeps the original ROM optional/private.

## Local validation
- 10/10 CP457 Python unit tests PASS, including the real privately mounted ROM cross-check.
- CP455 C frame delta unit test PASS under Clang 17 -O2 and under ASan/UBSan; LLVM IR emitted.
- CP455 4-frame *synthetic* RAM fixture processed and audited: 4 frames, 3 changing sprite snapshots, zero changing palette snapshots, 4 frames with enabled sprite records. It is NOT a real gameplay capture, despite consuming authentic ROM bytes for source verification.

## Next action
1. Resolve GitHub Actions runner availability or install compatible MAME locally from a reproducible dependency bundle, without modifying any master binaries.
2. Verify emulator launches with the Basic Fun user-owned variant; note its ROM CRCs differ from public MAME US revision 7 and may issue mismatched checksum warnings.
3. With actual original gameplay, record `0x400` bytes of sprite RAM and `0x300` bytes palette backing RAM per frame using CP455 MAME Lua, and collect original screenshots/timestamps.
4. Apply this CP457 source audit; review on-screen pose and actor identities before Treatment D conversion and independent CAP0 staging.

## Protections
CP125 Golden Master, CP380 Arcade Master, Royal Rumble and original sprite artwork remain unchanged. Draft PR #37 stays unmerged. No arbitrary source poses or move timings certified.
