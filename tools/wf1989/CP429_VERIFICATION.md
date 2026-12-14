# CP429 verified source-sequence engineering checkpoint

Baseline: corrected CP428 at a0595b04cfe07321458dfd100a87b543c8fdc62d.
Implementation commit: a65fb67ae28654e0834b467d936efb45cf5decd7.
CI artifact retention fix: 5eb4908e33440e45b8bf441d2638be761cf39445.

Verified GitHub Actions: https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49185285442

- source-sequence: PASS. Clang strict optimized C11 build, Python capture-file contract and synthetic-format native C integration tests, ASan/UBSan and LLVM IR output.
- ghidra-source-sequence: PASS. Official SHA256-pinned Ghidra 12.2 imported the compiled native original-RAM reader, decompiled read_words, wf89_tracker_frame, wf89_sprite_decode and main; log contains SWF_CP429_SOURCE_SEQUENCE_GHIDRA_PASS.
- CI evidence: CP429-Ghidra-sequence-evidence, CP429-LLVM-sequence-evidence (uploaded workflow artifacts).
- Protected Golden Master, CP380 Arcade Master and Royal Rumble: unchanged. No main branch merge.
- Original 1989 consecutive RAM captures: **not present** in the engineering test session. No source wrestler ownership certification, no playable eight-person roster certification, no native mixed-source match render.

Planning percentage remains 70%. The new pipeline is for genuine-source frames when available, not synthetic substitutes for released art.
