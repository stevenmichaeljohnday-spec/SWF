# Super WrestleFest CP511 — native registry integration (WIP)

## Verified input and boundaries
- GitHub checked against CP510 head 6f993aba70f93208bbd0be7ca998b9960d1a88b0 before edits.
- CP510 donor archive: 846 original sheets, 846 approved geometry sheets and 1,692 source-authored-rate lanes, all reference-only.
- The protected Golden Master ZIP contains complete native source. A read-only copy was built with Clang 17 using supplied SDL2 headers and matched the 1,200-frame regression digest 74c7ed06cbd31352.
- CP125, CP380 and Royal Rumble unchanged. No automatic playable roster registration.

## New implementation
- src/build_manifest.py exports a strict source-rate TSV from private CP510 reference data.
- src/swf511_registry.h and .c import native-side source IDs, frame counts, default rates and separate original/approved artwork paths.
- swf511_prepare_pair rejects unverified role, contact/release, effective runtime timing, relative positioning, scene, and opt-in evidence.
- Authored default rates do NOT establish real runtime image_speed, gameplay roles or cross-wrestler synchronisation.
- Synthetic all-flags-true test is a software contract, NOT a genuine donor move authentication.

## Test
From repository root: bash create-a-pro/cp511/tests/run_ci.sh

When private CP510 original/approved library is available, run src/build_manifest.py to export its full index, then run tests/run_ci.sh with the TSV path and tests/test_cp510_manifest.py with the extracted library and index.

Local Clang strict, ASan/UBSan, LLVM IR, private 1,692-lane index and image-path tests passed. Remote Ghidra 12.2 Java 25 workflow checks four native symbols only. Do not claim remote Ghidra passed until actual workflow logs are examined.

This initial engine-facing interface does not modify eng_state or connect an unverified donor move to gameplay. Subsequent work should use the existing swfrm_host_live_adapter / swfrm_match_coordinator after a real independently authenticated role/timing proof exists.

Do not close CP511 or invent percentage progress until CI and Google Drive evidence are verified.
