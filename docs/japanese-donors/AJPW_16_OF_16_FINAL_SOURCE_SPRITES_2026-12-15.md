# All Japan Pro Wrestling 1993 — COMPLETE original sprite donor library (16/16)

**Completion:** 15 December 2026. **Source extraction complete: 16 distinct named wrestlers.** Source-original references only; no native-game integration. Does not certify artistically treated WrestleFest sprites.

## Canonical consolidated artwork
**Verified Drive file:** [SWF_AJPW_16of16_Final_Sprite_Donor_Checkpoint.zip](https://drive.google.com/file/d/115bq517qkJX6zms981yHEVSEanTKU-1t/view)

Drive ID: `115bq517qkJX6zms981yHEVSEanTKU-1t`  
Bytes: **752,589**  
SHA-256 from both local ZIP and Drive metadata: **`f8628d37e628e0eec34527ee19adb245578e00b586e549c88cd42c800a4278da`**  
Drive original preview: [AJPW 16/16 source-pixel contact sheet](https://drive.google.com/file/d/15klLB13BtU4zP8sgT37I42tCahgHUXq0/view)  
Existing original ROM: [Zen-Nihon Pro Wres (Japan).zip](https://drive.google.com/file/d/1hdjPfHSbJXxZB6xq_SfXaavB0EhilCaD/view). Source .sfc 2,097,152 bytes CRC32 `E00FDC09`, SHA256 `f467125f8d3fa84396f606ea6dd66bdfebf2752e0abe3ef47342a0c3d4eb1756`. ROM **not** included in donor archive.

### Complete original roster
| Row | Wrestler | Provenance |
| --- | --- | --- |
| 1 | Giant Baba | Previous source-verified capture |
| 2 | Jumbo Tsuruta | Previous source-verified capture |
| 3 | Mitsuharu Misawa | **New original match** MISAWA vs OGAWA |
| 4 | Toshiaki Kawada | **New original match** KAWADA vs KIKUCHI |
| 5 | Akira Taue | **New original match** TAUE vs OGAWA |
| 6 | Kenta Kobashi | Previous source-verified capture |
| 7 | Masanobu Fuchi | **New original match** FUCHI vs KIMURA |
| 8 | Yoshinari Ogawa | Previous source-verified capture |
| 9 | Tsuyoshi Kikuchi | Previous source-verified capture |
| 10 | Rusher Kimura | Previous source-verified capture |
| 11 | Stan Hansen | **New original match** HANSEN vs KIMURA |
| 12 | Terry Gordy | **New original match** GORDY vs KIMURA |
| 13 | Dan Spivey | Previous source-verified capture |
| 14 | Steve Williams | **New original match** WILLIAMS vs KIKUCHI |
| 15 | The Patriot | Previous source-verified capture |
| 16 | Johnny Ace | **New original match** ACE vs KIKUCHI |

Eight new original matches executed in Mesen 2.1.1 from unchanged source ROM, each with:
- Named original Japanese SELECT screen at frame 1120, identifying target wrestler.
- Original in-ring match screenshot at frame 1440 showing target's name on HUD.
- Original SNES OAM (544), VRAM (65536), CGRAM (512) dumps from the same frame.
- Source-rendered transparent original-colour RGBA PNG from native OAM attribute `0x60`, SNES sprite mode 1 (8/32), VRAM byte base `0xC000`, second table displacement 8192 bytes.
- Independent native C11/libpng pixel verification built with strict Clang. **All 16 selected original sprites match 14,943 / 14,943 opaque source pixels exactly, with no RGB differences.** LLVM IR emitted. Prior eight source originals were checked again against their archived screenshots. All checks passed.
- Source assets, original HUD images, memory dumps, verification logs, and complete manifest included in the verified archive.

### Capture navigation and reproducibility
The eight original named selection paths use SNES controller-port 1 in Mesen, with the baseline 1993 game-selection script documented in earlier `mesen_ajpw_named_ring_capture.lua`. The targeted navigation windows before the confirm input:

| Target | Directional controller input windows, in emulator frames |
| --- | --- |
| Misawa | right 965–984 |
| Kawada | right 965–967, 1020–1022, 1075–1077 |
| Taue | down 965–967 |
| Fuchi | right 965–984; down 1020–1022 |
| Hansen | right 965–984; down 1020–1039 |
| Gordy | right 965–999; down 1020–1039 |
| Williams | up 965–967; right 1020–1022 |
| Ace | left 965–967 |

Game confirms at 1180–1194 and original images captured at frame 1440. All eight menu targets independently confirmed by source original screenshots, not costume inference.

### Boundaries
**No moves, animations, gameplay, playable slots, render-engine assets or opponent AI were imported.** Leave Golden Master, CP380 Arcade Master, Royal Rumble and NJPW CP13 unchanged. Preserve original PNGs as source originals; do not apply WrestleFest palette/geometry adjustments until separately reviewed and approved. Next technical stage is reference-only visual Treatment B evaluation, not re-extraction.

This workstream **closes AJPW original sprite extraction 16/16** and is for incorporation into the next real consolidated Super WrestleFest checkpoint. Avoid creating an extra checkpoint solely for the numbering. Ghidra 12.2 remains available under existing repository GitHub Actions when static binary analysis is useful; **no original-game Ghidra disassembly is claimed** in this extraction completion.
