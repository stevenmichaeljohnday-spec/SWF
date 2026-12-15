# Super WrestleFest — CP505, reusable real-pixel animation donor bank

**2026-12-15. Deliverable: a usable new source-artwork asset, not another analysis of existing metadata.**

## What is in this checkpoint

- `outputs/swf505_recovered_animation_bank.swf505` is a **33,021,084-byte** seekable, lossless, original-RGBA animation bank. All source pixels were reconstructed from the user's original RetroMania `CP482/private/*.yytex` files and their original sprite rectangles. Original CP503 SHA-256 was checked for every frame during export.
- **1,692 individually addressable source-named clips** (846 `In` and 846 name-correlated counterparts), across all **25 original wrestler source groups**. **11,541 frame references**, **10,578 unique original 140×140 RGBA source canvases**. Repeated frames are losslessly deduplicated; 116 blank original frames preserved.
- `src/swf505_bank.h` and `src/swf505_bank.c` implement a **reusable native C library API**: `swf505_asset_open`, `swf505_asset_query`, `swf505_asset_frame`, `swf505_asset_close`. Direct frame lookup (index, role, ordinal) fills a caller-owned **78,400-byte** RGBA8888 buffer. The same source also builds a command-line extraction utility.
- `outputs/swf505_source_clip_manifest.json` maps original wrestler/source sequence names, source sprite IDs, original frame counts and bank addresses to the native API. Every entry explicitly sets duration, role, timing, and pairing authentication to **unverified**. It is directly usable by the Wrestler Factory and Universal Move Library as a **raw donor-asset ingestion layer**, without asserting completed engine integration.
- `previews/CP505_25_Wrestler_Native_Bank_Contact.png` displays 150 original source frames **read through the new native library**, independently compared against CP503 original-canvas hashes. No pixels regenerated; only nearest-neighbour thumbnail scaling and compositing on a labelled contact sheet.

## Genuine verification

- Strict Clang C11 `-Wall -Wextra -Werror -Wconversion -Wshadow -pedantic`; LLVM IR emitted; native shared library linked and invoked; ASAN/UBSAN full-bank reads pass.
- **11,541 of 11,541** source-frame SHA-256 references match the source audit independently after decompression. Native C decoder verifies zlib and per-image CRC32; Python verifier checks all stored SHA-256 digests against the original CP503 source catalogue.
- All 1,692 clips enumerated through native C API and 5,076 sample frame extractions (first, midpoint, last of every clip) succeeded. Full native verify decompresses every unique frame.
- Nine synthetic malformed-bank mutations rejected; synthetic sample RGBA outputs were compared byte-for-byte.
- Ghidra 12.2 **headless CI script included**. Its status is only verified upon independent Actions log review. Ghidra checks compiled library functions, not game semantics or actual paired-move synchronisation.

## Rebuild and consume

All commands operate on the standalone CP505 archive. There are no modifications to the Golden Master or CP380 arcade master.

```bash
bash tests/run_tests.sh
clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic src/swf505_bank.c -lz -o /tmp/swf505_bank
/tmp/swf505_bank outputs/swf505_recovered_animation_bank.swf505 --verify
/tmp/swf505_bank outputs/swf505_recovered_animation_bank.swf505 --extract 0 0 0 /tmp/source_frame.rgba
```

For direct embedded C use, compile `src/swf505_bank.c` with `-DSWF505_NO_MAIN`, link `-lz`, and include `src/swf505_bank.h`. `role=0` is the **literal original `In` name hint**, `role=1` the **name-correlated other source sequence**; these are not verified performer/recipient semantics. Ordinals are original source ordinals, not elapsed times.

To reproduce the exact bank *from original private source* (not needed to use the supplied binary), rerun:

```bash
python3 src/export_bank.py --evidence inputs/CP503_source_pixel_frame_evidence.csv \
 --candidates inputs/CP502_role_counterpart_candidates.csv \
 --atlas-index inputs/CP482_texture_atlas_bank.csv \
 --donor /path/to/CP482/private --decoder /path/to/swf482_decode --out /tmp/cp505_rebuild
```

Check `export_report.json` `bank_sha256` against the regenerated package. The exporter uses standard lossless zlib, packs originals without recolouring, and never guesses timing.

## Source and limits

- Source CP482 user-provided original RetroMania master: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q
- CP503 original-source pixel evidence: https://drive.google.com/file/d/1-FubIPk-Nhi1uiZ_YIdMtgC5qJ6tYTSG/view
- CP504 original-frame motion review: https://drive.google.com/file/d/19bqHZm3k07Tl00twKgoJJT_bs2uISZ1d/view
- Concurrent development: https://github.com/stevenmichaeljohnday-spec/SWF/pull/37
- Permanent workflow: https://github.com/stevenmichaeljohnday-spec/SWF/blob/cp381-create-a-pro/docs/HANDOVER_PROTOCOL.md

No RetroMania match engine, CPU logic, game modes, control logic, AI, or game-loop recreation. This is original **donor art**, not an approved WrestleFest visual conversion, not a retimed animation, and not a validated attacker/recipient two-wrestler pairing. Do not ship commercial donor artwork publicly without rights clearance. The binary source-pixel bank is delivered inside the **private user's Drive/ChatGPT checkpoint**, and is **not** committed to the public GitHub repository.

**Next work:** determine which recovered source sequences provide genuine paired move animations from source-verified evidence; agree the visual conversion standard; feed validated assets to the existing independent Wrestler Factory/UML production systems. No more repetitive source-pixel QA checkpoints.
