# CP442 — Full 38-wrestler 2012 intake + cross-game bulk factory

Date: 2026-12-14. Parent: CP441 branch commit `3f01bf3af6b4e33f5b1dd897302461b26eb81920`.

## Purpose: wholesale integration, not one move at a time

CP442 moves the project back to broad-source processing. The prior focused submission experiments (CP439–441) remain optional components; no further special priority goes to the Sharpshooter.

## Results from the **actual user-supplied original archives**, this checkpoint

- All **five** Drive-hosted WrestleFest Premium extracted app parts were accessed and read in isolation.
- **38** distinct `Sprites/Character/*/wrestler.zip` archives located and independently indexed.
- **23,339 source SST image files decoded, scaled and bundled as genuine 41%-size PNGs**, with metadata indexed independently (CP399 signed scale; source decoded RGBA4444 palette). The private ZIP `CP442_2012_41percent_all_38.zip` contains every pose entry, with original raw SST source SHA256 recorded in the frame index. **6,796 per-actor filename-sequence groups** indexed; these are *source-name groups*, not 6,796 independently certified timed combat animations. No cross-wrestler sprite substitution.
- Candidate-only 2012 family groups: grappling/throws 6,183; submissions 1,970; locomotion 1,064; aerial 1,056; strikes 907; presentation 761; weapons 579; tag 342; reversals 76; **unclassified 10,401**. Those keywords are discovery aids. They are not presumed behaviour or accurate mechanics labels.
- Reproduced **38 original 2012 idle sprites at exactly 41%** in a conventional non-generative visual review sheet. Neither sprites nor roster images were generated. **All 38 do have an actual source `idle.sst` frame**.
- **Private full sprite bundle verification PASSED**: 23,339 ZIP entries, full ZIP CRC pass, 38 actor-specific source-file SHA256 checks and exact original RGBA pixel equality after nearest-neighbour scaling on one real idle frame per wrestler. Bundle SHA256: `2130492d49709a19cdd010bcb41e008af8cc1d37f5efb549fa455ad95f28046e`. This is asset fidelity certification, **not** native gameplay animation verification.
- WWF Superstars CP436: **8** source candidates, **2 authenticated original single poses** (Hulk Hogan and André) plus two already existing native binary package files. Six other actors remain visually unverified, no invented sprites. Their native `.pak` packages still contain temporary inherited combat, not independent complete characters.
- RetroMania: **11 named GameMaker state symbols** taken from CP419's verified source audit, spanning kickout/pin, reversal, environment/cage and submissions. CP419 previously found **403** distinct wrestler state symbols, but the complete current `data.win` is **not** locally mounted. The CP442 importer now accepts the original `data.win` directly, performs a bounded read-only FORM/STRG traversal and imports the full recovered set when present. That capability is tested with a small synthetic FORM fixture, NOT with the original RetroMania game this checkpoint.
- Native Clang C11 full catalogue validation passed for **23,358 records** (23,339 2012 + 8 Superstars + 11 RetroMania). Additional 23,339-record synthesized stress test passes. Sorting of source/actor/asset keys is **O(N log N)**, not a quadratic one-by-one prototype. Native gameplay-ready records: **zero**, by design.

## Engineering delivered

- `bulk_stage.py`: complete multi-part recursive 2012 animation archive intake; canonical original-pixel decode; independent actor and sprite SHA256; safe archive names; per-actor grouping and family discovery; 41%-scale private PNG export **and single-ZIP bulk output**; 1989 actor/native-package intake; original RetroMania STRG state catalogue option; stable combined bulk native TSV output. No source sprites checked into the development repository.
- `wf_bulk_gate.[ch]`: source neutral native C factory interface validating source provenance, actor identity, unique asset keys, source scale, native package readiness, and independent native promotion gates.
- `wf_bulk_validate.c`: CLI validates all real source records from TSV with Clang/LLVM and ASan/UBSan.
- `roster_review.py`: conventional non-generative 38-member sprite artwork sheet generator.
- `verify_bundle.py`: complete private sprite bundle CRC/index audit and 38 independent source-to-PNG pixel-fidelity comparisons.
- `test_bulk_stage.py`, `test_bulk_gate.c`, and CI: source-only synthetic tests in GitHub; genuine original archive verification in local private checkpoint. Ghidra inspects only OUR compiled C bulk registry, not an unavailable original game executable.

## Reproduction against the user-owned source archives

```bash
python3 tools/multisource/bulk_stage.py \
  --part /private/WrestleFest_Part_01.zip --part /private/WrestleFest_Part_02.zip \
  --part /private/WrestleFest_Part_03.zip --part /private/WrestleFest_Part_04.zip \
  --part /private/WrestleFest_Part_05.zip \
  --wf1989 /private/SWF_CP436_Hogan_Authentic_DualPalette_Native_Checkpoint.zip \
  --output /private/CP442_metadata --private /private/CP442_staged --emit-zip
clang -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined \
  tools/multisource/wf_bulk_gate.c tools/multisource/wf_bulk_validate.c \
  -o /tmp/wf_bulk_validate
/tmp/wf_bulk_validate /private/CP442_metadata/wf_bulk_stage.tsv
```

`--emit-zip` writes the entire 23,339-asset 41%-size PNG library into a single private ZIP with each frame's identity hashed into its path. **This completed successfully in CP442.** Add `--emit-frames` only when separate PNG files are explicitly required by downstream native packers; producing 23,339 filesystem files is slower than streaming a ZIP. The included 38-wrestler review sheet uses actual source frames. The supplied standalone Savage archive separately passed a complete 608-frame pixel-equality staging test. `verify_bundle.py` checks ZIP CRC and samples each of the 38 actors directly against its original `idle.sst`.

## Not finished: clear native-gameplay limits

This is a **real bulk resource integration and production factory improvement**, not 38 newly playable native independent wrestlers, not completed multi-source match physics, and not RetroMania gameplay execution. Existing 2012 original iOS execution still requires genuine GLES2 functionality (CP438); original source timing and contact positions require verification against native gameplay. WWF Superstars still needs complete source animation sequences and native identity independence. RetroMania GameMaker executable mechanics need decompilation and observed timing, not names alone.

Next: convert the 38 per-wrestler pose groups into actual **native packaging and actor event profiles in batches**, measuring source anchor alignment and refusing stock dependency substitution. In parallel process all RetroMania state/texture sources when original assets are mounted, complete 1989 actor animations, and solve the 2012 original executable GLES2 rendering path. Perform real native screenshots and combat regression before claiming playable integration.

**Protected references:** Golden Master, six CP380 archives and Royal Rumble sources are unmodified. Development PR #37 only. Project completion remains provisional 70% until verified playable gains.
