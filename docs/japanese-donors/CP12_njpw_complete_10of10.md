# CP12 — New Japan Pro Wrestling (1993): 10/10 named standing sprites recovered

**Roster donor extraction complete for the original 1993 Super Famicom title.**
Only source-authentic original-colour standing/idle wrestler body artwork was extracted. Animations, moves and combat engineering are out of scope.

| Slot | Wrestler | Original-pixel body | Native PNG size |
|---:|---|---|---:|
| 1 | Jushin Thunder Liger | `NJPW_Jushin_Thunder_Liger_in_ring_standing_ROM_native.png` | 50×73 |
| 2 | Hiroshi Hase | `NJPW_Hiroshi_Hase_in_ring_standing_ROM_native.png` | 52×77 |
| 3 | The Great Muta | `NJPW_The_Great_Muta_in_ring_standing_ROM_native.png` | 44×80 |
| 4 | Riki Choshu | `NJPW_Riki_Choshu_in_ring_standing_ROM_native.png` | 42×80 |
| 5 | Big Van Vader | `NJPW_Big_Van_Vader_in_ring_standing_ROM_native.png` | 50×87 |
| 6 | Scott Norton | `NJPW_Scott_Norton_in_ring_standing_ROM_native.png` | 46×87 |
| 7 | Tony Halme | `NJPW_Tony_Halme_in_ring_standing_ROM_native.png` | 46×83 |
| 8 | Tatsumi Fujinami | `NJPW_Tatsumi_Fujinami_in_ring_standing_ROM_native.png` | 38×80 |
| 9 | Shinya Hashimoto | `NJPW_Shinya_Hashimoto_in_ring_standing_ROM_native.png` | 53×75 |
| 10 | Masahiro Chono | `NJPW_Masahiro_Chono_in_ring_standing_ROM_native.png` | 45×84 |

## Provenance and architecture

Mesen 2 Lua scripts navigated the original game to named matches of each wrestler against Jushin Thunder Liger; the live match HUD identifies the selected wrestler. The source game's **544-byte OAM**, **65,536-byte VRAM** and **512-byte CGRAM** were captured at the live in-ring frame. The source is the original Shin Nihon Pro Wrestling: Chou Senshi in Tokyo Dome — Fantastic Story (Japan) SNES ROM. Liger is positively identified as the common opponent.

A newly developed SNES 4bpp planar-tile renderer reproduces the original assembled wrestler artwork **directly from game memory**; no grey GUI sprite sheet or screenshot crop is necessary. Verified OBJ base byte offset 0xC000; the player's sprite attribute is 0x60 and Liger's is 0x22. The referee, HUD and floor-shadow entries are excluded. No AI, retouching, recolouring, interpolation or new pixels.

Tool: `tools/donor_extractors/snes_oam_original_pixel_renderer.py`.

## Verification

- **10 unique named wrestler bodies, 10 native RGBA images.**
- Clang/libpng validation: **10/10 pass**; no residual viewer-grey, no partial-alpha pixels, nonempty transparency.
- Each file has its source memory SHA256 hashes, original OAM indexes, original palette verification and output SHA256 in CP12 manifest.
- Complete package includes 10 bodies, 9 named match evidence screens, 27 memory dump files, standalone reconstruction scripts, checksum manifest, validator source and consolidated contact sheet.
- The ZIP is tested against CRC and has SHA-256 `d99584fd1012d39a32abdb3fcc000d1c85c0cc9bcbe52c4913ce76cc7063f86b`, size 401,171 bytes.
- A byte-for-byte rebuild from packaged source dumps passed **10/10**.
- Vader's separate entrance armour remains preserved from CP11, and is not substituted for his in-ring body.
- The source ROM itself is not included in the recovery ZIP.

## Next donor title

**All Japan Pro Wrestling (1993): 0/16 named wrestler bodies formally certified**. Earlier anonymous captures remain available for matching and must not be discarded. Apply the same per-character original-matched OAM/VRAM/CGRAM technique; AJPW uses HiROM and may require different graphics offsets/OAM attributes.

**Protected project boundaries:** Golden Master, CP380, Royal Rumble, native gameplay engine untouched.
