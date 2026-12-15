# CP384 — WrestleFest Premium 1.05 (2012) donor audit

**Source:** User's Google Drive extracted folder `WrestleFest_Premium_1.05_ios_5.0 (Unzipped Files)`. Original archive 369,402,355 bytes. Content inspected directly, 13 December 2026.

**Scope:** Experimental Create-A-Pro/Sprite Factory, scene/arena research. This branch is draft and unmerged. Do not modify protected Golden Master or accepted CP380 Arcade; Royal Rumble remains frozen.

## Authenticated SML V1.1 structure

- `Data/WSTable/WrestleStyleList.sml`: 95 move IDs (0–94), including `WS_DIVING_ELBOW_DROP` (59), `WS_PERFECT_PLEX`, `WS_MILLION_DOLLAR_DREAM`, `WS_COBRA_CLUTCH`.
- `Data/_SpriteEditor/WrestleStyleListForSprite.sml`: 95 matching move names, each mapping to `SpriteIndex`/`SpriteCount`. All 95 move IDs/names align.
- `Data/AnimationTable/WrestlerAT.sml`: 269 animation IDs (0–268), frame arrays of 24 slots, actual frame counts, facing/offset, opposing animation, layer priority, hurt timing.
- `Data/_SpriteEditor/wrestlerData.sml` (also a wrestler-specific `wrestlerData.sml`): numerical sprite-offset records. **The inspected Savage-specific file** has 1,093 records (0–1092), each with a named `.sst` frame and positioning offsets.
- `Data/_SpriteEditor/SpecialSpriteTable.sml`: 5 special sprite ranges, including entrance sequence range starting at sprite 603, clothesline, springboard and tag team leg drop.
- `Data/Wrestler/00_Randy Savage/SuperStarWSTable.sml`: 9 status groups, with attack IDs referencing the 95-move table. Status 7 offers attack 59 = diving elbow drop, status 8 offers attack 60 = tag elbow drop.
- `Data/Wrestler/00_Randy Savage/EntranceInfo.sml`: animations 197 and 198; `WrestlerAT.sml` identifies these as `Entrance Walk 1` and `Entrance Walk 2`.
- `Data/AssetInfo/animLayer.sml`: 269 animation layer records, useful for layered motion decisions.

## Validation performed

A C11 donor SML validator was compiled with Clang 17 (-O2, -Wall/-Wextra/-Werror), emitted LLVM IR (-emit-llvm), and ran with ASan+UBSan. Six key files passed count/ID, move-name, sprite-range, active animation-frame and Savage-status attack cross-reference checks: **95 moves, 95 move mappings, 269 animations, 1,093 offsets, 9 Savage status groups, 5 special sprite entries, 0 unresolved validator errors**.

**Important donor exceptions, not generic engine behavior:**
- `WS_USE_WEAPON` (move 64) has `SpriteCount=0`, `SpriteIndex=0`; do not reject as an invalid range.
- Animation IDs 189/190/191/196 have `OpposingAnim=1001/1001/1002/1000` (weapon-related nonlocal references); preserve as external tokens. Their runtime meanings are not fully proven.
- `Data/Contents/General/AllArenaTable.sml` ends with a mismatched `<ARRAYEND|SSuperStarInfo>` tag. Do not silently rewrite the donor.
- Base `AllSuperStarTable.sml` declares 13 records but contains 8 visible records. Its declared count cannot be used blindly.

## 2012 roster and environment leads

Verified `AllSuperStarTableDLC01..04` contain Big Boss Man, Sgt. Slaughter, Road Warrior Animal and Hawk, Mr. Perfect, and other 2012-era wrestlers. Data/Wrestler also lists DiBiase and Piper and later sets including Kevin Nash and Dusty Rhodes; directory presence is not proof of playable availability or extracted graphics.

Arena catalog names 5 base arenas (SmackDown, Raw, WrestleMania, Royal Rumble, Saturday Night's Main Event) plus 4 DLC arenas: Old Survivor Series, WrestleMania 27, **WCW Nitro 1998**, Old Raw Is War. This is evidence for arena *descriptors*, not yet usable backgrounds.

## Current block / controls

Drive extraction exposes the hierarchy and SML files, but `Sprites/Character/00_Randy Savage` and `Sprites/Arena/ARENA02` were empty during this inspection, and no `.sst` file surfaced in Drive search. **Do not certify image assets or rendered animations until the actual frame payloads have been fetched, decoded and visually inspected.** This may be a partial extraction.

- Model 2012 move IDs as foreign keys, translate into native independent wrestler animation/moveset metadata.
- Keep real-world 1990 wrestler physical calibration and 1991 WrestleFest arcade look authoritative.
- Use `donor_mapping.h` as a typed, strict boundary, not as an instruction to overwrite native engine data.
- Keep 2012 donor binaries/SML out of GitHub; commit only original interoperability code and audit notes.
- No Arcade, Rumble, or mainline changes. Native render/gameplay acceptance remains outstanding.

## Additional independent-wrestler comparison

The inspected Savage and Cena `BaseInfo.sml` values differ:
| Field | Savage | Cena |
|---|---:|---:|
| Energy | 120 | 100 |
| HealEPS | 1.0 | 1.4 |
| WalkFactorX | 350 | 315 |
| WalkFactorZ | 300 | 270 |
| RunFactorX | 600 | 600 |

Eight of nine status-group attack lists differ. The 2012 architecture demonstrably supports per-wrestler movement and stamina values plus independent move selections. These are **2012 donor values**, not November 1990 Super WrestleFest gameplay tuning.

The generic `_SpriteEditor/wrestlerData.sml` and Savage-specific `wrestlerData.sml` both have 1,093 indexed sprite records. Only 611 of 1,093 frame filenames match at corresponding positions; 34 of 1,093 numeric offset pairs differ. Do not assume filename or offset identity merely because record IDs align.

The local Clang audit additionally ran five negative tests (out-of-bounds sprite index, excessive animation frames, invalid attack ID, nonsequential move ID and truncated SML), all correctly rejected. The original donor files remain outside GitHub.
