# RetroMania native frame resolver

Private source: \`RetroMania_Original_Animation_Sheets_REPAIRED.zip\` (25 wrestler folders, 161 RGBA sheets, 15,944 distinct sprite sequences and 128,439 frame index rows).

The verified local source bank is built by \`build_bank.py\`. It validates ZIP CRC, every PNG, index identity, source and canvas crop rectangles, and duplicate keys; outputs \`SWFRM01\` portable little-endian frame records (26 bytes each). The native Clang C11 \`swfrm_native.c\` performs sorted lookup by wrestler/source sprite/frame, libpng crop retrieval, and original-canvas alpha composition with no recolouring or resizing. The standalone \`swfrm_probe\` and synthetic test use original source geometry and independent pixel fixtures, with no commercial assets in GitHub.

**Local user-owned verification**: 25/25 authentic idle frames byte-identical in independent C/libpng and Python/Pillow reconstruction. 128,439 index rows all validated; 161 PNGs CRC and boundaries PASS; Clang optimized and ASan/UBSan PASS; LLVM IR emitted. Source archive SHA256 \`70fa7a9ee951c6d3fa176ef419d6e9d2d278b11799fbd118fc47f53d73253a83\`; index SHA256 \`31b6641d754a1bd33db9b207c1310ef811df2c6770f7caeb5d5d6af6bb7c4c7b\`.

**Not certified**: RetroMania artistic treatment, exact action timing, victim/attacker paired gameplay and hitboxes, native match playback, arena layers, or Universe scenes. Candidate animations are source identifiers, not native gameplay contracts.

Protected Golden Master, CP380 and Royal Rumble remain untouched. Source and clean-room tests may be committed; private source art must not be committed.
