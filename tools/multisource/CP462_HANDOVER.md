# CP462 — Authentic Hogan source bank and factory identity evidence
14 December 2026. Baseline CP461. Overall completion **70% unchanged**.

## Evidence
Original approved CP447 Hogan Treatment D source-side palette (`tools/multisource/wf1989_treatment_d_data.h`) has exactly **13 distinct RGB input colours**. Original CP460 MAME source bank 0 has **16 hardware palette slots / 13 unique RGB values**. **All 13 match exactly**, and no other bank among 0–15 has an identical complete set. The programmatic audit used the original GitHub palette recipe and the 600 genuine source RAM captures. Original Superstars attract-mode video also displays Hogan wrestling during these frames.

For **this capture**, bank 0 is source-backed Hulk Hogan artwork. Captured geometry supplies **29 relative pose states**, **36 transitions** and source emulated frame interval **17,408 µs (57.44485 Hz)** across 600 frames. These are source-bank geometries, **not 29 certified moves, a complete animation library, or a guarantee of no bank reuse in other game states**.

Private source ROM remains SHA-256 `93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6`.

## Engineering
- `cp462_hogan_palette_gate.py`: fail-closed 13-colour capture-specific original-input-palette proof against approved recipe, ROM hash, pose counts, and unique hardware bank.
- `test_cp462_hogan_palette_gate.py`: synthetic wrong-colour, wrong-ROM, duplicate-bank and pose-metadata rejection tests; local PASS. The separate authentic-data audit also PASS.
- `CP462_factory_hogan_source_binding.json` maps the capture-specific bank and pose evidence to **Hogan performer ID 0x1989000000000015, config ID 19890021** in the established independent Wrestler Factory. Remaining seven entries are untouched/unassigned. **No native playable animation or source move binding enabled.**
- GitHub Actions CI workflow added; **fresh CI must be checked before claiming success**.
- 13 input RGB values are now authenticated, but Hogan's separate **nine outstanding Treatment D output colour decisions remain unapproved**, with no repaint applied.

## Ghidra / protection
Official Ghidra 12.2 + Java 25 remote smoke job PASS, [run 49331733229](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49331733229); the private ARM Superstars executable has **not** been analysed in Ghidra yet. Do not upload private ROM/ELF to public GitHub.

Golden Master, CP380 Arcade Master, Royal Rumble, historical geometry, Treatment D and 2012 Savage-based 41% starting scale remain untouched. RetroMania artistic standard undecided. **70% unchanged**.

CP462 standalone private archive contains palette comparison visual, exact source proof, factory stage manifest, regression code and SHA-256 checksums. CP461 is preserved separately with all 600 frame metadata and source sprite review contact sheets.
