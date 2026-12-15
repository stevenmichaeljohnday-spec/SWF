# CP464 — Actual 38-Wrestler WrestleFest 2012 Roster and Animation Inheritance

Date: 14 December 2026. Parent CP463 GitHub head: `906bdb29df66057087b5c2b8a4b809cff25d7f09`. Overall progress estimate **76% provisional**, recalibrated upward from the CP463 **75%** baseline for genuine source-wide 38-character intake, original animation coverage reconciliation and verifiable new native gate; **not** for new playable wrestlers.

## Complete source restoration

Recovered five **real user-supplied** WrestleFest Premium 1.07 source archives from Google Drive folder `1YygHAK_w_I1U75aIG8G6fxek1AKVHRJ5`. Original zip integrity verified (including 38 nested wrestler.zip archives); all 23,339 SST sprite files present. The original 2012 Data/Wrestler SML folder also contains one metadata-only `_Sample_` entry that **does not** constitute a 39th playable package. All 38 real source package directories have BaseInfo.sml, wrestlerData.sml and SuperStarWSTable.sml. Source archive SHA256s and nested package/SML SHA256s preserved in the private source manifest. No ZIP modified.

Original 38 unmodified `idle.sst` source sprites decoded, nearest-neighbour scaled to the previously approved initial 41% and presented in a 1424×975 review image. No AI generated or repainted artwork, no change to 2012 conversion standard.

## Reconciliation results

**Eight true source-name identity overlaps** against the original 1991 and 1989 benchmarks: Jake Roberts, Randy Savage, Big Boss Man, Sgt. Slaughter, Animal, Hawk, Mr. Perfect and Ted DiBiase (`05_Million Dollar Man`). Their original 2012 artwork and source animation data are supplementary variants of existing identities. Three of these master identities (Savage, Boss Man, DiBiase) are actually present in the CP463 eight-entry Superstars catalogue; five others are existing 1991 wrestlers whose master catalogue entries still need connection. The other **30 are candidate master identities** relative to this bounded baseline; we have not asserted they are all novel across the entire Super WrestleFest project.

The native C11 intake gate `cp464_2012_intake.[ch]` cross-references the real original 38 source archive digests, reviewed identity links and original animation coverage without writing source, gameplay, roster or Golden Master. Strict gate requires 38 source packages, 269 animations per actor, 2,669 authored sample positions per actor, 6,607 fully covered wrestler-animation combinations in aggregate, and 60,667 populated vs 40,755 placeholder samples. Rejects missing original source evidence, hash reuse, actor identity conflict, category mismatch or incomplete database. It **does not** assign new original 2012 engine actor IDs, native playable character packages or fabricated move IDs. All gameplay and native move-import flags remain false.

## Source animation coverage verified independently

Source original shared `WrestlerAT.sml`: **269** authored animations; **2,669** ordered samples per wrestler; **101,422** across 38. Source `wrestlerData.sml`: **1,093 source sprite alias IDs per wrestler**. Separate independent recalculation of the five-part source reports exactly **60,667** non-placeholder samples, **40,755** placeholders, **6,607** fully populated wrestler-animation combinations, **18** partial, **3,597** entirely placeholder. The eight overlapping wrestlers contribute **1,382** fully populated combinations and **12,702** non-placeholder sample positions. The 30 candidate new wrestlers contribute **5,225** fully populated combinations and **47,965** non-placeholder positions. These are frame samples **not certified native animations/moves**; their original runtime frame cadence is unverified.

## Engineering verification

- Python source crawler enforces specific original five ZIP SHA256s and the shared animation-table SHA256, original ZIP and nested SST CRC, source folder correspondence and explicit bounded alias table, fail-closed.
- Real-source private C fixture compiled and passed strict Clang C11 `-O2 -Wall -Wextra -Werror -pedantic`, `AddressSanitizer/UndefinedBehaviorSanitizer` and LLVM IR.
- Public synthetic C fixture validates the exact aggregate contract, alias safety, absent metadata and collision gates without distributing proprietary source data or sprites.
- GitHub CI and Ghidra 12.2 headless source-neutral analysis workflows committed for verification. **Both remote CI workflows passed**, verified directly from GitHub Actions readback: Clang/LLVM run [49342915611](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49342915611) and Ghidra 12.2 headless run [49342915579](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49342915579), 48 compiled native functions recovered. Ghidra analysed project-authored C, not the original proprietary executable.

## Source-shared moves review

Extracted original 2012 `WrestleStyleList.sml`: **95 original source moves** with original source move IDs and names. Created private review JSON/CSV; semantic equivalence to WrestleFest 1991 has **not** been assumed, with all source-to-native crosswalks marked `REVIEW_REQUIRED`, avoiding duplication of known move mechanics.

## Protected original code

Golden Master, CP380 Arcade Master, Royal Rumble, 1991 move definitions, 1989 Treatment D source artwork and the 2012 Savage 41% initial scale unchanged. No new native gameplay claim. Original wrestlers' source artworks remain in private user-owned archives, NOT the GitHub repository. New source-derived artwork review JPG belongs to this CP464 private checkpoint only.

**Next:** integrate the five previously unloaded original 1991 master identities into the Configurator, stage 30 new identity records in review state and link original 2012 source frame sequences only where already verified; preserve existing mechanics and require native gameplay/in-match visual certification before promotion. Maintain parallel RetroMania source research and independent native engine work.
