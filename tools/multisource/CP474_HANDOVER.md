# Super WrestleFest — CP474 authentic-source evidence gate

14 December 2026. Parent CP473. Overall project baseline **76%** remains unchanged.

## Actual engineering

1. `cp474_verified_pair.[ch]` provides a reusable roster-neutral source-data integrity gate for independently selected attacker/victim animation pairs. It calls the established CP443 `wf_sa_pair_at` interface; validates the full original source ordinal relationship; resolves each paired 16-hex frame-key into its PNG; checks input length, original 41%-stage PNG width/height, actual SHA-256 against an externally reviewed asset ledger, and decodes each full PNG via libpng (CRC/format validation). Duplicate/ambiguous ledger pins, placeholders, external-opponent tokens, missing files, invalid or oversized images, corrupt PNG bytes, incorrect dimensions and mismatched hashes cause rejection with **no partial result commit**.
2. The generic `cp474_verify_source_bank.c` CLI accepts an actual CP443 `SWF43ANI` binary, an **independently reviewed source-bank SHA256**, an image directory, externally approved per-asset hash/geometry ledger, and explicit attacker/victim/source animation IDs. It validates bank hash first; then loads original CP443 binary using `wf_sa_load`; then invokes CP474 to verify paired sprite bytes. It cannot auto-approve source evidence: caller-supplied pins still require human provenance review. No donor bytes are needed in GitHub.
3. `cp474_make_fixture.py` constructs two copyright-free deterministic PNG images and an original, structurally valid synthetic version-2 `SWF43ANI` bank for GitHub CI. These are **strictly synthetic**, not actual recovered 2012 art. Their byte hashes are deterministic fixtures, not claim of original donor identity.
4. Local strict Clang17 C11, ASan/UBSan and LLVM IR tests pass. Full local test links CP473's explicitly labelled test-only WF source runtime shim, because the actual CP443 `.c` file is not present in the local handover. **GitHub CI is configured to link the genuine repository CP443 source runtime** and to run the complete source-bank loader/PNG verification CLI against the structured binary fixture. Remote results must be independently checked.
5. Ghidra 12.2 workflow uses a checksum-pinned official build to inspect a Clang-compiled executable containing the genuine CP443 animation reader plus new CP474 pair verifier and CLI. It proves structural compilation only, not real donor sprite authenticity, gameplay or animation timing.

## Explicit non-certification

The present CP473/CP474 handover has **no authentic SWF43ANI donor binary and no complete authenticated original 2012 paired PNG library**. Therefore no real 2012 paired-source sequence has been certified. The approved CP467 Randy Savage 41% raster remains a **single reviewed pose**, not a complete paired clip. Even a passing hash gate means only that bytes match the supplied pins; it cannot establish artistic provenance, animation cadence, measured soles, grip-contact alignment, native combat move mapping or correct impact/recovery. All those certification flags remain false. No generated replacement sprites or artwork alterations.

## Protection

No modifications to the Golden Master CP125, accepted Arcade Master CP380, Royal Rumble, immutable approved 1991 original-wrestler geometry, Hogan/André benchmarks or original pixel artwork. GitHub PR #37 remains draft/unmerged. The local CI fixture may contain no commercial donor assets.

## CP475 target

Locate/import the authentic CP443 donor bank and full reviewed 2012 paired PNG sequence, with an *independently reviewed* SHA256 ledger. Run CP474 against real bytes, then measure artist-authored foot/grip anchors frame by frame and reconstruct source-to-native timing against CP472/CP473 actual native grapple traces. Only once the true native engine renders the complete pair through impact and recovery, and collision, opponent response and animation ownership are independently verified, should wrestler gameplay certification be considered.
