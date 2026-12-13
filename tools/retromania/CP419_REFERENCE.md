# CP419 — RetroMania reference library intake (metadata-only)

Baseline: CP418 native paired-action laboratory; overall project completion remains **67%**. CP419 does not certify new gameplay or change protected builds.

## Evidence recovered, 13 December 2026
- User's Colab produced 11 ZIP packages and a manifest of **958 file records**. Seven packages (001, 003, 005, 006, 007, 008, 009) were retrieved and passed complete ZIP CRC checks. Packages 002/004 contain large audio banks; 010/011 contain installers, not core mechanics.
- data.win: **73,641,532 bytes**, SHA256 f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10. GameMaker FORM with **31 bounded top-level chunks**, including SPRT, SCPT, OBJT, CODE, FUNC, STRG, TXTR.
- Read-only STRG scan: **43,710 decoded entries** out of **43,711** declared and **403 unique gml_Script_state_wrestler_* symbols**.
- **98 external .yytex textures** recovered; Macho Man, Hawk, Animal sprite groups physically verified.
- The genuine machoman_0.yytex is a **4096 × 4096** sprite atlas. hawk_sprites_0.yytex and animal_sprites_0.yytex are also 4096 × 4096. cage_0.yytex is 512 × 1024. Original artwork stays outside Git.
- LLVM llvm-objdump identified RetroManiaWrestling.exe as a **PE32+ x86-64 Windows GUI executable**. Binary was not executed.
- Clang 17 compiled the read-only texture probe with strict warnings; LLVM IR emitted. AddressSanitizer+UndefinedBehaviorSanitizer checks passed for Savage, Hawk, Animal and cage sheets.
- Existing GitHub Ghidra workflow .github/workflows/ghidra.yml offers headless verification of the native CP418 bridge. Ghidra is **not locally installed**; do not report it as locally executed.

## GameMaker symbol names directly observed
- gml_Script_state_wrestler_kick_out
- gml_Script_state_wrestler_pin
- gml_Script_state_wrestler_pinned
- gml_Script_state_wrestler_sunset_flip_pin
- gml_Script_state_wrestler_wrestlefest_dogpile_pin
- gml_Script_state_wrestler_performing_reversal_irish_whip
- gml_Script_state_wrestler_climb_cage
- gml_Script_state_wrestler_hit_cage
- gml_Script_state_wrestler_on_cage
- gml_Script_state_wrestler_performing_cage_slam
- gml_Script_state_wrestler_grapple_cobra_clutch

## Further named mechanic distinctions
- **27** STRG names match KickOutOfPin, including source sprites for Macho Man and other wrestlers.
- **27** STRG names match KickOutOfSunsetPin, a distinct named animation category.
- **51** source strings contain dogpile, including AI eligibility/permission checks and dogpile target positioning names.
- Named pin-breakout mechanism: pinBreakoutPoints, scr_returnStartingPinBreakoutPoints.
- The string _gameFramesPerAnim exists but its values and runtime scheduling remain unmeasured.
- No ladder-specific STRG name was recovered by a simple case-insensitive search for 'ladder'; **absence of the word is not proof the game cannot support ladders**.

These are **symbol-name evidence only**, not proof of frame timing, control windows, collision, damage, AI or game-mode behaviour.

## Compiled GameMaker CODE cross-reference
Read-only CODE traversal found **6,022** indexed compiled code records and bounded bytecode for all selected state symbols (the source bytecode remains local and is never checked into Git). Examples of actual nonzero compiled block lengths:
- kick-out: **1,476 bytes**
- normal pin: **4,844 bytes**
- sunset-flip pin: **11,308 bytes**
- WrestleFest dogpile pin: **2,264 bytes**
- Irish-whip reversal: **13,720 bytes**
- climb cage: **2,908 bytes**
- cage slam: **4,264 bytes**
- pin breakout points helper: **220 bytes**
- knockdown recovery helper: **388 bytes**

These are compiled bytecode sizes, **not** animation frames or move durations. The resource and CODE cross-reference shows named implementations, but no direct dynamic play verification.

## Cross-library engineering direction
1. **Wrestler Factory:** source-agnostic independent actor registration, image atlas, sprite roles, stable IDs, move namespace, capability flags.
2. **Universal Move Library:** classify GRAPPLE, PIN, KICKOUT, REVERSAL, CAGE, RECOVERY without confusing GameMaker state symbols and native 1991 move IDs.
3. **Native engine:** source-independent input, contact, animation, impact, reaction and recovery signals. Do not assign fake timing constants.
4. **Isolated validation:** explicit development-lab gates and per-actor source eligibility; no stock mechanic silently presented as authentic 2012/RetroMania behaviour.
5. **Evidence:** screenshots of sprite atlases prove the source art is available, not that native gameplay is correct. Real native frame capture remains mandatory.
6. **Protection:** no modifications to Golden Master, CP380 Arcade Master or Royal Rumble.

## Outstanding
- Source-frame timing, input windows and kickout/reversal semantics remain unmeasured.
- CP418 independent combat dispatch, collision anchors and recovery still require native integration and visual certification.
- Local Ghidra unavailable; GitHub workflow requires verified CI execution.
