# CP488 — Authentic RetroMania runtime CODE and authored animation-rate recovery

Continues CP487 native source-paired sprite/geometry/occupancy evidence. Prior CP125 Golden Master, CP380 Arcade Master and Royal Rumble are **not modified**.

## New source-authenticated recovery
- Reopened the original user-owned RetroMania GameMaker `data.win` (73,641,532 bytes, SHA256 `f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10`).
- Parsed the original resource directories: **6,022 CODE entries, 3,913 SCPT entries, 18,893 SPRT entries**.
- Extracted eight **actual original binary CODE spans** (7,780 bytes total, including 5,520 bytes from `state_wrestler_performing_bear_hug`), authenticated by source file offset, size, SHA-256 and code aliases. This is bytecode extraction **not GML source decompilation**. Private original bytecode remains in user-only CP488 archive, not public GitHub.
- Recovered authored speed setting and speed mode for **all 18,893 original sprites**, and the original 60 FPS base game step rate from GEN8. Speed mode 0 means frames per second (6,912 original sprites); mode 1 means frames per game frame (11,981 original sprites). [GameMaker manual](https://manual.gamemaker.io/monthly/en/The_Asset_Editors/Sprites.htm) documents both modes.
- In the Bear Hug source pair, Smash's `spr_SmashPerformBearHug` has authored 30 frames/second. Animal's `spr_animalInBearHug` and Hawk's `spr_hawkInBearHug` have authored 1 frame/game step. At the source game's base 60 FPS, resource defaults predict different frame ordinals. **This is NOT evidence the real fight runs them at different speeds:** the wrestler-state GML may change `image_speed`. Do NOT conflate an authored sprite default with the actual effective match animation timing.

## Native code and validation
- `cp488_extract_gm_runtime.py` recovers exact source binary spans and all speed metadata from user-owned source.
- `swfrm_authored_speed.[ch]` preserves both source speed modes and samples original-resource default ordinals, fail-closed after the first complete source cycle rather than inventing loop/recovery logic.
- `swfrm_code_evidence.[ch]` verifies original-bytecode SHA256 and ties existing source-pair lookup to a verified original CODE span. It **never** grants gameplay authorization.
- `test_cp488_runtime.c` checks asymmetric 30FPS/1-per-step playback, invalid timing inputs, original bytecode integrity and corruption rejection. CI builds under Clang optimized and ASan/UBSan, emits LLVM IR and runs Ghidra 12.2 on SWF's compiled native ELF.
- In the separately packaged private CP488 artifact, **18 newly rendered** 320×240 source-default-rate frames from Smash/Animal and Smash/Hawk match an independent Python/Pillow reconstruction with **zero differing RGBA bytes**. Eight original CODE segments, all 18,893 SPRT rows, native test logs and compact side-by-side original-art evidence are included.

## Explicit unsolved production gates
Verified original **effective** move animation speed, actual attacker/victim event alignment, GameMaker hitbox implementation, native contact/reaction synchronization, Universal Move Library production authorization, arena room layering, remaining provisional geometry profiles and RetroMania-specific art treatment. These must be certified individually against source before calling the move playable.

No ROM or private donor graphics/bytecode uploaded to public GitHub. Previous stage's original pixels and geometry untouched.
