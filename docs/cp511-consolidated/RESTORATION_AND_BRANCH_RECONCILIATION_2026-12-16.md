# CP511 WIP — Restoration and reconciliation (16 December 2026)

Status: source restoration / branch reconciliation. No CP512 checkpoint advancement, no playable animation acceptance, no merge.

## Original DRIVE_PARTS.json recovered and validated

The registry already exists at `docs/cp511-consolidated/DRIVE_PARTS.json` (Git blob `1164dffd0d80463213eac2af6863bd8f3761aa2b`). A byte-identical local copy was reconstructed and verified using `git hash-object`. The raw file remains absent from the Google Drive folder, though its data is intact on GitHub. Each of five raw Drive parts passed recorded SHA-256 verification. Concatenation yielded exactly 197,760,969 bytes and SHA-256 `3d55fa367443010e631d3d29d10ede0ebfd13183555a03975be1c20340e81c09`; ZIP CRC integrity passed.

## External dependencies restored in separate directories

- CP482 complete source: recovered four original Drive parts; each part matches the CP482 manifest. Concatenated ZIP matches `b0c39b917931c23f44e253934d08bd1033d028d1012645680fcf00398d162f04`; 176 ZIP entries pass. Original assets `data.win` and YYTEX remain private, not committed.
- Aseprite 1.3.18.7 source: original SHA-256 `51942914c0d714a840e9e4c69a88e5455b83c15c32005f811263773fda620618` verified; extracted independently; not distributed.
- Skia Linux x64: original SHA-256 `a327e89b244f24cecaa34eb37544bae00d447b96c583d26ed29d6a3ad2e8a8b8` verified; extracted independently; not distributed.
- Supplied CP125 Golden Master, SDL2, Randy Savage donor, Basic Fun and WrestleFest ROM ZIPs individually passed integrity and were staged without overwriting source archives. Local fingerprints recorded, but the originals lacked independently authenticated expected hashes.
- Six CP380 Arcade Master ZIPs individually passed integrity; protected source archives remain untouched and are referenced separately.
- RetroMania CP510 approved reference package is recovered from CP511 consolidated contents and CP482 original textures/source data are restored. The older RetroMania original upstream Drive folder returned 404; no re-extraction or unapproved treatment work began.

Clang 17, ASan+UBSan, LLVM IR and authentic CP482 source-frame probe passed (`SWF_CP482_SOURCE_RECONSTRUCTION_AND_NEAREST_PASS`; `SWF_CP482_SOURCE_PIXEL_PASS spr_AxIdle 0`; `SWF_CP482_NATIVE_BUILD_SANITIZER_LLVM_PASS`).

## GitHub branch disposition

Comparisons against `cp511-consolidated-master-wip` at `8bf9986b017f5c3ca588b5149ab3534b2f9248cd`:

| Branch | Ahead / behind | Decision |
|---|---:|---|
| cp511-aseprite-build | 0 / 2 | Already ancestor; no merge |
| cp511-actor-following-movesets | 0 / 5 | Already ancestor; no merge |
| cp511-fullcolour-rgba-factory | 0 / 6 | Already ancestor; no merge |
| cp511-native-reference-gate | 0 / 8 | Already ancestor; no merge |
| cp511-wrestler-factory-native-audit | 0 / 7 | Already ancestor; no merge |
| cp381-create-a-pro (draft PR #37) | 0 / 3 | Older draft; do not overwrite |
| cp511-bulldog-reference-led-v03 | 1 / 3, diverged | Rejected V03; retain archival, do not merge |

PR #37 remained open/draft with head `8b763c3f2702f54f6fa5aaaae80103ec83dd4930` at inspection. No unmerged *approved* parallel change requiring a merge was found. Live refs must be rechecked before later writes.

## Outstanding independent CI blockers

- Aseprite run 49757875717: Clang build succeeded, Lua import/export failed at `import_export.lua:5: Missing script params`. Actual editable file / PNG / JSON atlas acceptance is pending.
- Native/Ghidra run 49757875355: `clang-llvm` succeeded; Ghidra job failed during apt update due HTTP 403 at `packages.microsoft.com` (Ubuntu noble InRelease), before analysis. Do not count as Ghidra code-verification failure.

Keep CP125 Golden Master, CP380 Arcade Master, Royal Rumble, user-approved artwork and rejected Bulldog V02/V03 frozen. No newly generated animation, no donor restarts, no gameplay certification and no automatic checkpoint advancement. Source archives remain local/private, not published in GitHub.
