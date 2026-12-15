# CP450 — source-pixel grapple/contact diagnostic lab (14 Dec 2026)

Baseline: CP449, with project completion held at 70% provisional.

## Code and testing
- `cp450_contact_lab.[ch]`: source-neutral original RGBA alpha-mask analyzer, nearest opaque pixel pair via bounded two-pass Manhattan distance transform, opaque overlap counts, source-only output and no implied collision or impact.
- `swf_contact_propose_translation`: optional *reviewed* per-character landmark point in both original sprite images, bounded proposed relative victim x/y translation. Rejects absent approval flag, transparent/off-image landmarks, excessive corrections and malformed sprite geometry. The proposal is not a gameplay certification.
- Tests: `test_cp450_contact.c` and `test_cp450_stress.c`. Second test compares 1,024 deterministic randomized alpha silhouettes against exhaustive brute-force ground truth.
- Strict Clang17 optimized, AddressSanitizer/UndefinedBehaviorSanitizer, LLVM IR all PASS locally. Independent GitHub Actions workflow committed; remote result not claimed unless verified.

## Genuine original-source visual measurement
- Recovered WF2012 Savage #63 Atomic Drop (12 frames) / Jake Roberts #64 Atomic Dropped (9 frames), reconciled by CP449.
- All 12 original 41% source sprite frames drawn with native Clang C/libpng compositor and independently RGBA decoded for contact diagnostics.
- At default origins (142,183) / (178,183), 9 of 12 frames have at least one alpha-pixel overlap. Frames 8,9,10 (0-based) have **7 pixels** minimum Manhattan silhouette gap and no overlap.
- Neither alpha overlap nor nearest pixel distance demonstrates an anatomical grapple, true impact or a legitimate native hitbox.
- Optimized and ASan/UBSan native executable produced byte-identical PPM evidence and per-frame metrics CSV.
- The full zipped CP450 engineering checkpoint stores original-source subset privately, compiled native renderer source, CSV, PPM/PNG diagnostic and tests. Do not upload donor sprite assets to GitHub.

## Release boundaries
- CP125 Golden Master, CP380 Arcade Master and Royal Rumble unchanged. No native engine source, match dispatcher or gameplay mechanics changed. Draft PR #37 remains unmerged.
- No player or move gets new native visual certification; physical contact still requires reviewed landmarks and real match evidence.
- Treatment D 1989, independent Savage 2012 artistic refinement and RetroMania treatment remain as previously specified.
- Ghidra not locally available; no reverse engineering in CP450.

Next CP451: per-frame explicitly verified anatomical grip coordinates, dynamic joint/actor translation and smoothing, mapped native impact timing and actual in-match visual certification.
