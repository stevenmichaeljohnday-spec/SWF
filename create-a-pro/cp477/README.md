# CP477 — RetroMania GameMaker source-neutral texture importer

Actual RetroMania `.yytex` external texture references from the user's Drive contain `2zoq` (BZip2 + modified FIOQ). Original artwork is never modified or embedded in GitHub.

- `swf477_yytex.c`: C11 bounded decoding, source input immutable; validates declared dimensions, BZip2 unpacked length, FIOQ stream and exact output pixel count. Invalid inputs do not partially mutate output.
- `swf477_extract_rect`: pixel-exact atlas crop.
- `swf477_frame.c`: bridges original raster crop to CP476 per-frame transform metadata (anchors / geometry kept separate from source pixel data).
- `swf477_probe.c`: reads source files read-only; reports dimensions and FNV64 pixel digest.
- Synthetic test suites provide invalid/truncation checks and atlas/geometry invariants. CI compiles via Clang/LLVM and can inspect native executable with Ghidra. No donor artwork is checked in.

**Real-source verification (14 Dec 2026):**
- `uwc_ring_0.yytex` SHA256 `29e4b8d4550e3d3e928cd2b6d1a4d8764f45b9fb53ade0667cd883eba6b59b4d`; 512x512 source RGBA FNV64 `88eed239e3fbb8e9`.
- `always_sunny_0.yytex` SHA256 `8b3d1c3322c604deb128801aef76528628c1fa65ba1a0cd518731d59de58f583`; 512x256 source RGBA FNV64 `d696132130d239c5`.
- Pixel digests matched independent local Python decode and Clang C decoding. Ring/apron atlas art only: no identified wrestler frame atlas, kickout state graph or gameplay evidence.

Format reference: https://github.com/brunardo19/GameMaker-QOI-decoder/blob/main/Specification.md (GameMaker modified QOI; note complete 5-bit extended run required to decode the two authentic source samples correctly).

To build: `clang -std=c11 -Wall -Wextra -Werror -O2 swf477_yytex.c swf477_probe.c -lbz2 -o swf477_probe`, then `./swf477_probe source.yytex`.

Ghidra workflow inspects **our compiled native importer** and checks for known symbols; it does not reverse-engineer the RetroMania executable. Approval gates: artist treatment, character frame coordinates, timing and actual in-ring native rendering remain outstanding.

Protected: CP125, CP380, Royal Rumble, all previously approved visual treatments. PR #37 remains draft.
