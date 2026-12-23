# Super WrestleFest — CP504 Source-Frame Motion QA and Non-Destructive Wrestler Factory Evidence

**15 December 2026. CP504 is a donor-artwork quality-control workstream, not a game-mode or runtime engineering milestone.** CP503 original source-pixel evidence is independently reproduced and structurally measured, without inferring playback speed, move roles, two-wrestler coupling, game rules or character mechanics.

## Original source and verification basis

- CP503 reconstructed 11,541 original 140×140 RGBA source frames covering 846 **name-correlated** candidate sequences across 25 original wrestler groups; 50 original YYTEX atlas pages. The original pixel audit source SHA-256 is recorded in `inputs/audit_report.json`.
- CP504 consumes the exact CP503 source-pixel hashes and original visible-pixel bounding boxes, verifies CP503 source-evidence SHA-256 after decompressing, and checks every ordinal and per-sequence sprite ID. No sprite graphics are regenerated or artistically modified.
- Generated `outputs/source_ordinal_geometry.csv` contains original visible bounds, original source frame hash, source frame ordinal, repeated-source-pose check, raw per-step bounding-box-centre motion in thousandths of a source pixel, bounding-box IoU parts per million, and visual review flags. These are not frame durations, collision data, animation physics or proof of scene registration.
- `outputs/candidate_motion_qa.csv` offers 846 auditable candidate rows: original sprite IDs, complete frame counts, blank frames, adjacent identical artwork, source canvas edge touches, centre shifts at least 35 px and nonoverlap. **35 px is only a chosen source-artwork review threshold; a flagged frame is not necessarily incorrect.**
- `outputs/motion_qa_native.tsv` uses a strict 17-column original-artwork QA schema. Its three role/time/pair-authentication flags remain zero throughout.

## Validated metrics

- **846** source-name relationships, **25** wrestler groups, **144** move-name stems, **11,541** original source frames.
- **116** original fully transparent frames; **149** adjacent identical source-image frames; **419** source frame bounds touching an edge of their original 140×140 canvas.
- **37** successive source-frame bounding-box centre displacements at least 35 px, each requiring review rather than automated repair; 3 successive nonblank bounding-box pairs with no intersection.
- **617** candidates have unequal source sequence frame counts. Only **151** candidates are free of the selected *visual QA flags*, **not certified full moves**. **58** candidates contain at least one transparent original source frame. Source roles, timing and synchronisation are **not authenticated**.
- Preview `previews/CP504_source_motion_review_examples.png` shows six confirmed original-source pixel examples from five original YYTEX atlases, two frames at their actual recorded ordinals, resized solely with nearest-neighbour. SHA-256 of each original 140×140 image verified before display. Artwork is not artificially generated.

## Reproduction and evidence

`bash run_tests.sh` from this CP504 folder runs Python geometry unit tests; exact output regeneration and hash comparison; strict Clang `-std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic`; LLVM IR generation; independent native C source QA validator; 16 malformed-input mutations; Clang ASAN/UBSAN.

To reproduce the private source-artwork contact sheet, use the source decoder and 98 original YYTEX pages from CP482 original private archive. No raw commercial YYTEX donor assets are committed to GitHub. Original source must be restored only from the user's archive.

The GitHub CI file `.github/workflows/cp504-source-motion-ci.yml` independently re-runs from CP502/503 GitHub evidence, verifies all 11,541 original ordinal records and invokes checksum-pinned Ghidra 12.2 headless to disassemble the C validator (functions `main`, `parse_record`, `verify_record`, `validate_file`). A passing Ghidra log is **not** proof of original animation timing or wrestler-pair roles.

## Boundaries and next work

**Never conflate pixel content and source-frame ordinals with elapsed time.** CP504 provides source-backed QA evidence to the Universal Move Library and Wrestler Factory, not certification of paired wrestler animations. Next: inspect original source sequence metadata or runtime references to establish **actual** timing and pairing; obtain visual approval for the RetroMania-to-WrestleFest artistic treatment before any conversion pipeline is declared accepted. Do not recreate RetroMania controls, match AI, gameplay loops, or modes. Golden Master, CP380 Arcade Master and Royal Rumble untouched.

## Reference links

- Main development: https://github.com/stevenmichaeljohnday-spec/SWF/pull/37
- CP503 source original pixels: https://drive.google.com/file/d/1-FubIPk-Nhi1uiZ_YIdMtgC5qJ6tYTSG/view
- CP502 candidate original source geometry: https://drive.google.com/file/d/1pDu58kTVyM6QebDvwjSV-EVhO_dcqWYC/view
- CP482 private source master: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q
- Mandatory handover: https://github.com/stevenmichaeljohnday-spec/SWF/blob/cp381-create-a-pro/docs/HANDOVER_PROTOCOL.md
