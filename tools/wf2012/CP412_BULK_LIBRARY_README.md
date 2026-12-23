# CP412 â Multi-Donor Wrestler Factory asset and move libraries

Public source-neutral tooling. No original commercial game ROMs, pixel packs, typed game tables or character-specific data are committed here.

## Inputs
- Original WrestleFest Premium 2012 1.07 five-part extracted app archives (`WrestleFest_Part_01.zip` through `_05.zip`).
- Original BasicFun WWE 17 firmware image. The user-provided archive contains a SquashFS v4 XZ root filesystem and an embedded WWF Superstars US revision 7 ROM ZIP.
- 2012 art: each wrestler has a separate `wrestler.zip` SST archive, `wrestlerData.sml`, `SuperStarWSTable.sml` and gameplay metadata. Shared WrestlerAT and WrestleStyleList supply source animation/move definitions.

## Source verification achieved privately
- 38 independent 2012 wrestler archives with 23,339 distinct SST pixel files.
- 41,534 position references across 38 wrestlers; all 101,422 source animation-frame references resolve.
- 23,339 deduplicated authentic sprite textures converted to exactly 41/100 source size, preserving 41,534 independent authored anchor coordinates.
- 424 source positions flagged as clipped by the *temporary 256x320 preview canvas* â not rejected or automatically remapped.
- 95 common source move definitions, 342 individual status groups and 569 candidate references resolved across 38 source characters.
- 1989 Superstars original ROM (14 members) recovered from BasicFun firmware; exact MAME 16x16 bitplane layout indexed 16,384 raw sprite tiles. Original palette banks, character composition, animation logic remain pending.
- Clang strict C compiler, ASan/UBSan on all 38 source selectors, LLVM IR test output.

## Reproduce against owned local originals

```sh
python3 -m pip install pillow numpy
python3 tools/wf2012/audit_2012_collection.py \
  --part WrestleFest_Part_01.zip --part WrestleFest_Part_02.zip \
  --part WrestleFest_Part_03.zip --part WrestleFest_Part_04.zip \
  --part WrestleFest_Part_05.zip --out /private/2012_registry
python3 tools/wf2012/compact_2012_banks.py \
  --part WrestleFest_Part_01.zip --part WrestleFest_Part_02.zip \
  --part WrestleFest_Part_03.zip --part WrestleFest_Part_04.zip \
  --part WrestleFest_Part_05.zip \
  --registry /private/2012_registry --out /private/2012_41pct_banks
clang -std=c11 -Wall -Wextra -Werror -pedantic \
  tools/wf2012/wf_move_library.c tools/wf2012/test_move_library.c -o /tmp/moves
/tmp/moves
```

## Game integration and acceptance gates
This checkpoint is a **source asset and movement metadata library**, not 38 playable native 1991 wrestlers. The independent 1991 actor stat/AI/throw-matrix/combat extension, source-to-native animation compositor, input integration, per-pose contact, layer compatibility, entrance and Royal Rumble exclusion all require separate verified work. Existing Savage native slot 44 remains an isolated WIP with temporary `clone_of:0`; no protected builds or Royal Rumble code modified.

No source frame rate, move score probability, sprite colour-bank semantics, character collision volumes or 1989 wrestler frame ownership have been invented.
