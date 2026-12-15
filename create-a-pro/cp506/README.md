# Super WrestleFest CP506 — native source-name artwork access and 846 original-pixel move sheets

**New usable asset, not another CP502–504 audit.** 15 December 2026.

## What was delivered

- 846 separate original-source PNG sprite sheets, 11,541 frames total, 25 wrestler groups. Each PNG shows source `In...` and source-name-correlated counterpart sequences in *separate rows*, without artificially equalising frame counts. Original 140×140 RGBA canvases are placed losslessly on transparent 8-column sheets. Source frame order and pixels preserved.
- `assets/all_original_sprite_sheets/source_sheets.json` specifies each frame's original ordinal, lane, sheet coordinates and SHA-256, with explicit `role_authentication=false` and `timing_authentication=false`. Artist conversion unapproved.
- A new independent C `swf506_named_library.h/.c` library wraps the existing CP505 native decoder. It resolves clips by actual original wrestler group and source move-name stem, validates 846 original source IDs and frame counts against the bank, then serves original RGBA frames. This is direct asset access for Wrestler Factory/UML integration; it **does not** recreate a RetroMania gameplay engine, run animations, retime moves or claim attacker/recipient synchronisation.
- The source-name index is also available as `source_name_index.tsv` and `source_name_index.json` to connect game-side or asset-converter tools without opaque numeric candidate IDs.
- Real full-bank tests: all 846 source names resolve; 846 PNGs emitted; **11,541/11,541 PNG source frames** checked byte-for-byte via SHA-256 against CP503 independent original atlas recovery evidence, including empty/repeated frames. Strict Clang C11, LLVM IR, AddressSanitizer/UBSan, synthetic bank/index controls, 14 malformed-index mutation cases pass locally.
- Original artwork remains **private** in checkpoint archive, never committed publicly to GitHub. Github has only code, exact source metadata, original-name index, test fixtures and CI.

## Use

The private CP505 bank is an unmodified dependency. Extract CP505 and CP506 into a common parent folder (`CP505/`, `CP506/`). From that folder:

```bash
export SWF505_ASSET_BANK="$PWD/CP505/outputs/swf505_recovered_animation_bank.swf505"
bash CP506/tests/run_tests.sh
python3 CP506/src/export_sheets.py \
 --library CP506/build/libswf506.so \
 --bank "$SWF505_ASSET_BANK" \
 --index CP506/assets/source_name_index.tsv \
 --manifest CP506/assets/source_name_index.json \
 --mode all --output /tmp/source_sheets
```

To export a particular source group's original artwork use `--actor ax`, `--actor machoman`, etc. `--mode one-per-actor` gives one source-move example per group. See `src/swf506_named_library.h` for C API.

Each PNG shows animation **source ordinals**, not simultaneous live timing; placing source roles in rows is for asset selection and review only. Those PNGs are not final pixel-art conversions and must not be directly mixed into approved WrestleFest artwork until conversion is approved.

## Build/test

```bash
bash CP506/tests/run_ci_synthetic.sh # no commercial artwork; GitHub Actions
bash CP506/tests/run_tests.sh        # local real bank + one-per-actor sample PNGs
python3 CP506/tests/verify_original_sheets.py --sheets CP506/assets/all_original_sprite_sheets --evidence CP505/inputs/CP503_source_pixel_frame_evidence.csv
```

Ghidra checks the functions compiled into the native loader binary. A **Ghidra CI pass does not certify move semantics**; inspect GitHub Actions log before claiming pass. CP506 never modifies CP125 Golden Master, CP380 Arcade Master, or the Royal Rumble.

## Links / dependencies

- CP505 source dependency in PR #37: https://github.com/stevenmichaeljohnday-spec/SWF/tree/cp381-create-a-pro/create-a-pro/cp505
- Development branch PR #37: https://github.com/stevenmichaeljohnday-spec/SWF/pull/37
- Private CP505 original-art bank was previously delivered as `SWF_CP505_Complete_Importable_Original_Animation_Bank.zip`.

## Acceptance boundary

This milestone is a source-artwork **asset handoff**. Future work must move to actual WrestleFest conversion approval and real independent-engine asset ingest. Do not start another metadata or source-pixel re-audit. Do not manufacture RetroMania combat logic or universal timing.
