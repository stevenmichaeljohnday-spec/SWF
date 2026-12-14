# CP431 — independently verified native-pixel source pose compositor

Base CP430: 89340a8a5b6bfb8beb6d5f9a0b17c1db937a2df4.
Implementation CP431: 5bca7a9c06917d7fb7050b7b27eb9f89e21963b6.
GitHub Actions: https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49205406266

**Status: both CI jobs SUCCESS.**

- Clang strict C11 optimized C compositor regression: PASS
- Clang AddressSanitizer and UndefinedBehaviorSanitizer: PASS
- 8 Python integration tests: PASS (synthetic fixtures, NOT original source artwork evidence)
- LLVM IR symbol wf89_pose_render: PASS; artifact CP431-native-pixel-LLVM
- SHA256-pinned Ghidra 12.2 headless decompiled wf89_pose_render, wf89_render_sprites, wf89_sprite_decode and wf89_palette_rgb: PASS; artifact CP431-Ghidra-source-pose; log marker SWF_CP431_NATIVE_SOURCE_POSE_GHIDRA_PASS

GitHub commit-to-commit path audit: **exactly eight new files** in tools/wf1989/ and .github/workflows; no modification of the Golden Master, CP380 Arcade Master, main game engine, existing wrestlers or Royal Rumble.

This is source pixel extraction and source-review engineering, not genuine native gameplay integration or eight verified 1989 wrestler packages. A genuine original multi-frame RAM capture, source palette+tile archive, manually confirmed packet attribution, authentic SELECT/HUD and live native match proof are still required.

Planning baseline remains **70%**. Do not raise project completion percentage solely on this new toolchain.
