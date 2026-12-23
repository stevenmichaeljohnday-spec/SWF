# CP461 — authentic Superstars source pose / timing review
Date: 14 December 2026. Baseline CP460. Overall progress **70% unchanged**.

## Exact original evidence
Private source: original CP460 consolidated capture from authenticated Basic Fun firmware, ROM SHA-256 `93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6` (14 verified ROM chips). This is **not byte-identical** to canonical MAME US rev 7. The private ROM and ARM ELF remain excluded from public GitHub.

Rescanned all **600** authentic 1,024-byte sprite and 768-byte logical-palette RAM pairs from CP455 with timestamps **15,684,608 through 26,112,000 microseconds**. Every timestamp step is **17,408 us** (57.44485 Hz). Capture has **220 distinct whole-RAM sprite states**, **225 state transitions**, **226 consecutive state segments**, and **one constant palette RAM state** in this window.

Original MAME sprite records are reconstructed using source 16,384-tile geometry, palette index and flip bits. Palette-bank groups have translation-invariant relative pose geometry sequences:
- Bank 0, first in-ring sprite group: **29 distinct relative geometries**, **36 transitions**.
- Bank 2, second in-ring sprite group: **24 distinct relative geometries**, **29 transitions**.

Private CP461 checkpoint contains the exact per-frame source hashes, per-bank geometry fingerprint sequences, frame ranges and durations, source palette values, and non-generative pixel-isolation contact sheet. **Neither bank is assigned to a named wrestler**; banks may be reused in different game states. These are measured pose candidates, not completed actions or certified gameplay keyframes.

## Source/Factory engineering
- New `tools/multisource/cp461_source_timeline.py`: read-only SHA-locked frame/timing/pose analysis. It rejects wrong ROM, wrong RAM sizes, malformed frame order, output overwrite and unsafe source file names.
- New `test_cp461_source_timeline.py`: synthetic corruption and translation-invariance regression **PASS locally**. CI workflow `cp461-source-pose-timeline.yml` runs Python and native Clang/LLVM parity; CI outcome pending.
- `CP461_factory_source_review.json` references **all eight original independent Wrestler Factory performer/config IDs**, reserves two unassigned source-pose candidate groups, and leaves 0 approved complete animations. Hogan and André retain CP460 standing-pose Treatment D approval only. No native package or move binding authorized from these candidates.
- Exact source palette bank 0 and 2 RGB444 indices are available privately for reviewed Hogan Treatment D palette correspondence; the **nine outstanding Hogan colours remain unresolved**. No guesses applied.
- Original C sprite assembler tested locally with strict Clang C11 optimized and AddressSanitizer+UBSan; LLVM IR generated.

## Ghidra / CI
Ghidra 12.2 + Java 25 headless smoke workflow **PASS** (GitHub Actions [run 49331733229](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49331733229)), official release SHA-256 verified. This is **remote test-program analysis only**: recovered proprietary ARM executable has **not yet been decompiled**, and local Ghidra remains absent. CP461 fresh CI outcome requires readback before claiming green.

## Release gate / protected assets
No eight-character native move coverage or approved game-play animation sequence; no actor identities attributed solely from palette. Golden Master, CP380 Arcade Master, Royal Rumble untouched. Approved original geometry, WWF Superstars Treatment D, WrestleFest 2012 Savage-based 41% initial art scale unchanged. RetroMania treatment undecided. **70% unchanged**.

Next: review original footage against bank-isolated source poses, establish performer ownership per exact frame and identify action boundaries, then link only certified source events into CP459 independent native router; complete Hogan 9-color review and mandatory native in-match visual testing.
