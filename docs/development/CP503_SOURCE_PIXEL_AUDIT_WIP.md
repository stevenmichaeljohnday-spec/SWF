# Super WrestleFest — CP503 original-pixel animation candidate audit

**Date:** 15 December 2026. **Status:** Donor artwork extraction evidence locally validated; role names remain **name-only candidates**. No game engine or gameplay modes modified.

## Exactly what was accomplished

- Audited **846** CP502 `In<Move>` versus `<Move>`/`Perform<Move>` original-name candidate relationships across **25/25 RetroMania wrestler source groups**. These are NOT authenticated two-person move relationships.
- Original CP482 RetroMania source bank provided **50 distinct real YYTEX atlas pages**, checked against original source SHA-256 (per CP482 atlas manifest). Each original YYTEX page decoded by the native C `swf482_decode` tool, not redrawn or generated.
- Reconstructed the authentic 140 x 140 RGBA source canvas for all **11,541** candidate frames from their original crop rectangle and placement offsets. Hashed every 78,400-byte RGBA canvas with SHA-256. **226,203,600 source-canvas pixel positions** have been processed (includes transparency and repeated original artwork; not unique visible artwork).
- Independently determined **116 completely blank original source frames** (all 116 were already flagged as possible 1x1 placeholders in CP502) and **149 adjacent frame holds** with identical source-pixel SHA-256. **10,578 distinct SHA-256 canvas hashes** among 11,541 original frame references. Multiple frames can reuse identical original art.
- Established per-frame alpha coverage, opaque pixel count, visible bounding box, source atlas/page/crop, original sprite IDs and ordinals. All source canvas pixels preserved, no interpolation or inferred frame timing.
- Created a **25-wrestler contact sheet** of original source pixels: one source-name candidate for each original wrestler group, each with three selected frame positions from its `In` and counterpart sequence. This is a visual investigation aid, not evidence that those 2D frames synchronise or the wrestler roles are verified.
- Strict Clang C11 + LLVM IR + ASAN/UBSAN pass, independent C aggregate validator, Python exported-catalogue cross-check, and 15 malformed-input rejection tests pass locally. The remote GitHub CI Ghidra result **must be independently checked before claiming a CI pass**. Ghidra validates the compiled evidence checker binary structure only.

## Artifacts

- `outputs/source_pixel_frame_evidence.csv` / `.csv.gz`: all 11,541 per-frame original RGBA canvas SHA-256 records, alpha counts, visible bounding boxes, original sprite IDs and frame ordinal.
- `outputs/source_pixel_candidate_summary.csv`: per-candidate 846-row source-pixel quality/coverage record.
- `outputs/pixel_validation_native.tsv`: native evidence-validator input (846 records).
- `outputs/audit_report.json`: exact counts and report SHA-256 digests.
- `previews/CP503_25_wrestler_source_animation_candidates.png`: non-generated original-pixel candidate visualization; preview scaling uses nearest-neighbor only. **No RetroMania artistic conversion treatment has been approved.**
- `inputs/`: frozen source name and geometry catalogue, and source YYTEX manifest, to reproduce the audit from CP482 original user-provided private sources.
- `source/`: pixel-audit and preview generator, independent C verifier, Python consistency and mutation tests, pinned Ghidra 12.2 CI and source check script.

## Reproduce

Public evidence and Clang/LLVM local checks (no donor artwork needed):

`bash run_tests.sh`

Original-source YYTEX re-extraction and byte-for-byte evidence compare when you have CP482 source master extracted:

`CP482_SOURCE=/path/to/CP482 bash run_tests.sh`

Clang strict flags: `-std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic`. Native verifier requires an exactly-delimited 846-row TSV and rejects all role/timing-authenticated flags. Full original external YYTEX pages and commercial raw assets remain confined to user-provided private Drive source; **not committed to public GitHub**.

## Scope boundaries and unresolved evidence

- All `role_authentication` and `timing_authentication` values remain **0**.
- `In` is a **source naming hint**, not proof of an actor, recipient or synced two-wrestler interaction. Visual contact images show two independently extracted source animations, not a two-person coupled animation.
- No guessed animation frame duration, impact/contact event, role semantics or interpolation. Repeated source frames do not prove repeated time exposure.
- No game loops, AI, combat logic, match hooks, Royal Rumble or Golden Master changes. Protect CP125 Golden Master and CP380 Arcade Master in all circumstances.

## Permanent source references

- GitHub shared development PR: https://github.com/stevenmichaeljohnday-spec/SWF/pull/37
- CP500 verified independent native subsystem: https://drive.google.com/file/d/1yQC58tBEYugmA39mBmYrsMMdCJG4ao5F/view
- CP501 recovered source overlays: https://drive.google.com/file/d/1yd9kUNuxsn0NNsoqm5LoU8TgafY0_Qvo/view
- CP502 source name and geometry candidates: https://drive.google.com/file/d/1pDu58kTVyM6QebDvwjSV-EVhO_dcqWYC/view
- CP482 original source bank: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q
- Mandatory handover registry: https://docs.google.com/document/d/1A8wKQL-G5NDSIgsb8gomTaKDo_aex8X9EP3QXFZ-WGk/edit

**Next:** use actual pixel and metadata evidence to separate potential performer-victim paired-move artwork from coincidental naming, prioritize source-backed visual adjudication and original timing extraction; only then export approved candidates to the Universal Move Library and Wrestler Factory.
