# CP463 — Cross-source roster reconciliation and asset inheritance
Date 14 December 2026. Direct parent CP462. Overall baseline 75% (user-approved rebaseline); no additional percentage change is claimed.

## Engineering delivered
- Added `cp463_roster_reconcile.[ch]`: native C11 catalogue with distinct verified master wrestler keys, multi-library source configuration aliases, and source asset references. A duplicate master key cannot create a new wrestler, a reused source performer/config ID cannot claim a different master, and unreviewed identity/evidence flags fail closed.
- Asset intake preserves provenance while distinguishing exact source repeats, identical-content payloads, approved-role alternative art, and genuinely new semantic move candidates that require review. Reconciliation **never** certifies or creates gameplay moves and does not write to the native gameplay dispatcher.
- Added `cp463_superstars_bridge.[ch]`: real eight-entry independent Superstars registry, exact CP442 performer IDs/config IDs linked into one canonical key per wrestler; no actor-table IDs are guessed. Four originals are flagged solely to inform prioritisation, not to remove or overwrite assets. No pending source identity mappings are silently invented for 2012/RetroMania.
- 2012 animation architecture already exists from CP443: 269 shared source animations across 38 actors, 101,422 referenced sample positions, of which 40,755 are placeholders, 60,667 non-placeholder, and 6,607/10,222 combinations have full non-placeholder frame coverage. The new reconciliation module intentionally does not re-import these or make unsupported mechanical equivalence claims. 2012 actual roster-name matching against WrestleFest remains a dedicated evidence-review task.
- CI workflows added for Clang LLVM native tests and official Ghidra 12.2 headless symbol analysis on **our own compiled C code**. Authentic private ROM/ELF never enter public CI.

## Local checks
Strict Clang 17 C11 -O2 / -Werror / -Wpedantic: PASS. ASan + UBSan for both unit and real 1989 bridge tests: PASS. LLVM IR emits `swf463_ingest_asset` and `swf463_link_config`: PASS. Synthetic 38 cross-source asset imports do not create new master wrestlers; **not a claim of authentic 2012 wrestler import**.

## Preservation and gates
Golden Master, CP380 Arcade Master and Royal Rumble unchanged. Genuine in-match native visual verification required before character release. Zero new playable wrestlers certified by CP463. Hogan's nine Treatment D output colours unchanged. 2012 source scale remains 41% starting standard. RetroMania standard pending. CI/Ghidra jobs must be checked after GitHub push before claiming remote PASS. Baseline 75% unchanged.

## Verified GitHub Actions — 14 December 2026
- CP463 native Clang/LLVM, optimized C11, identity bridge and ASan/UBSan **PASS**, [run 49340114663](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49340114663), job 151832722500.
- Real headless Ghidra 12.2 recovered `swf463_ingest_asset`, `swf463_link_config` and `swf463_load_superstars_registry` from our compiled CP463 ELF: **PASS**, 42 functions, [run 49340114685](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49340114685), job 151832721963.
- This is native structure verification, **not** original private game decompilation or gameplay certification. The 75% baseline remains unchanged.
