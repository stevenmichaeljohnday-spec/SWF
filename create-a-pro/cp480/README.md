# CP480 sprite definitions and frame mappings

Scope: conservative legacy GameMaker FORM / SPRT / TPAG / STRG importer.
It parses source sprite names, source width and height, frame ordinal, TPAG page and crop rectangle. It is intentionally READ-ONLY and FAIL-CLOSED. Supports only the older GameMaker fixed-prefix sprite layout. Modern formats may differ and are not silently accepted.

Status: RetroMania original data.win or equivalent NOT PRESENT in the connected folder, local project archives or the CP475 full-backup manifest. No genuine wrestler sprite mappings are claimed. The 64 known texture-group names (including MachoMan, Ax, Smash, hawk_sprites, animal_sprites) are not sprite definitions.

Synthetic test result: SprTest ordinal 0 maps to TPAG 0 with page 0, x=2, y=3, width=8, height=10. The name and geometry are invented test fixtures, not authentic RetroMania assets.

Compile with Clang against the existing create-a-pro/cp479/swf479_gm_form.c and this CP480 source. The GitHub workflow builds optimized and sanitizer test binaries, emits LLVM IR and runs Ghidra on our own native parser. No retail RetroMania executable analysis or gameplay certification claimed.

No original donor asset uploaded. CP125 Golden Master, CP380 Arcade Master and Royal Rumble unchanged. Overall completion baseline remains 76%. PR #37 stays draft and unmerged.