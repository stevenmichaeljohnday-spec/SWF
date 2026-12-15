# British Bulldog (SummerSlam 1992) — sprite production second pass V0.2

**Status: artwork and contact-positioning REVIEW; not gameplay-ready animated sprites.** The approved Bulldog V4 standing sprite is preserved byte-identically (52 × 94 RGBA); neither palette nor body proportions are constrained by the old 1991 sprite bit-depth.

**Full evidence/artwork ZIP in Google Drive:** https://drive.google.com/file/d/1ctvqTPC5lluQmsL3e_WsbOB8BlUP1HRP/view

**ZIP SHA256:** `0b643154ff6343ea3c9014c0d7a60ebc8ad107d2c94f009ddb41c34eaf6af6b8` (16 entries; local zip CRC checks passed).

The visual sheet shows 7 source-faithful staging variants (idle, two walk anchors, run lean, punch/headbutt contact, mirrored turn) and 4 visual grappling **blockout** stages for each approved move:
1. Standard — Piledriver: tie-up, position, inversion, drop/release.
2. Secondary — Gorilla Press Slam: grip/lift, overhead hold, press release, impact/recovery.
3. Power — Delayed Vertical Suplex: grip/hoist, vertical hold, **sustained** hold, fall/recovery.
4. Finisher — Running Powerslam: catch, shoulder carry, running step, plant/impact.

**Important:** The opponent pictured is translucent original Hogan artwork solely used to visualise paired contact positioning. It is not a finished opponent animation. Direct rotation/translation of an idle sprite is neither an authentic punch nor any completed move animation. These visuals are choreography/storyboard scaffolding only; the previous AI poster remains unapproved.

The ZIP includes the unchanged Bulldog master PNG, translucent proxy PNG, 7 individual RGBA pose blocking files, 1800 × 2210 review sheet, 16-stage CSV and JSON, checksum manifest, portable C/Clang review validator and reproducible test script. Local **Clang -O2 and ASan/UBSan run PASS**, LLVM IR compiled and structural symbol checked. Tests validate file/manifest properties, **not finished animations**. No Ghidra run performed for this artistic blocking pass because no binary reverse-engineering change was required.

**Next gate:** independently authored Bulldog limb/pair artwork for each distinct frame; canonical landmark mappings and foot/contact anchors; verified donor frame timing; actual native combat dispatch; frame-by-frame renderer with depth/rope occlusion and visual match acceptance. Independent playable identity remains outstanding. No approved source sprites modified. Golden Master / CP380 Arcade / Royal Rumble protected. CP511 WIP, no artificial checkpoint increment.
