# CP373 — Approved Arcade championship artwork, actual native winners

**10 December 2026. Parent CP372. Scope: one Arcade terminal-presentation enhancement only.** The user explicitly defers accurate in-ring wrestler sprites until the Sprite Factory; recycled bodies remain accepted for engineering.

Native cumulative archive delivered in ChatGPT: **SWF_CP373_Arcade_Approved_Champion_Artwork.zip**. The GitHub repository tracks engineering documentation and does not host the complete native engine ZIP.

## Implementation

- Added read-only native `swf_arcade_champion.c/.h`: genuine tournament champion entrant ID from `swf_tournament_champion` selects a byte-for-byte-approved winner-specific PNG. 8 IC Title 1990 approved victory screens and 14 WrestleMania IV approved winner screens, identity mapping aligned to existing tournament roster ordering.

- All 22 original approved 1536×1024 PNG files copied without regeneration from the CP364 approved IC and WM IV design companion; 22 SHA-256 hashes stored in `development/CP373_Arcade_Champion/APPROVED_IMAGE_MANIFEST.json`. One-at-a-time decode cache avoids retaining 22 decoded full-resolution cards.

- The whole artwork is drawn nearest-neighbour in the 320×213 region of native 320×240; `B2 RETURN TO ARCADE` lies on a separate 27-pixel footer and never obscures approved art. Missing art falls back to CP372 textual champion screen. No-winner/no-champion situation retains its previous **explicitly unapproved** policy status.

- No wrestling gameplay, fabricated victories, match rules, roster production, or other game modes were changed.

## Real acceptance

- Clang native optimized rebuild **PASS**; LLVM ASan/UBSan `arc373test` passes **22/22 actual PNG decode/mapping/render cases** with buffer guards, invalid IDs, draw-area and footer protection.

- End-to-end native CPU tournaments with no injected results: **IC 1990 Akeem**, winner entrant `1`, frame `40893`; **WM IV Hulk Hogan**, winner entrant `0`, frame `74694`. Native final verdict / ticket commit / tournament end traces and matching approved image visually verified.

- In each genuine 320×240 champion screenshot, 72 sampled actual framebuffer pixels matched the exact approved source PNG at the renderer's nearest-neighbour coordinates. Original SHA-256 checks passed 22/22.

- Existing `arc372test`, `arcade368test`, `arc370test`, `arc365test`, `arc366test`, `ex367test`, `ui367test`, `wg362test`, `wg363test`, `arc371native` pass.

- Original Golden Master 1,200-frame digest unchanged `74c7ed06cbd31352`.

- Verified 3,001 ZIP entries, 2,964 inherited from CP372, three intentionally updated and 37 added; other 2,961 inherited files unchanged by CRC and size. ZIP SHA256 `ab04c3aed58baadd6da5fdcc4d434e827279582b1f2b3e5763dcd036d42b4dda`.

## Remaining

- The approved **completed bracket reveal before** winner-specific art is still outstanding, along with IC opening V3/bracket movie transitions, WM IV cinematic entrance/arena presentation, winner music and WM IV theme excerpts. No music or video acceptance claimed.

- Physical human-controller testing, disk persistence, final title/vacancy policy and event timing remain open.

- CLAM unavailable locally. Golden Master protected. CP364 design archive remains the approved source.

Reproduce from the ZIP: `cd CP366_Engine && make CC=clang arc373test && python3 development/CP373_Arcade_Champion/test_native_champion.py`.