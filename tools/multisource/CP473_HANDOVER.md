# CP473 — real native grapple-state cadence audit and cross-game paired-source inventory

Date: 14 December 2026. Parent CP472 (full consolidated archive). Project baseline **76%**, unchanged.

## Engineering delivered

1. `cp473_native_pair_timeline.[ch]` consumes the **real** CP472 frame-by-frame native-engine CSV and validates the full, exact 20-field schema, complete slot pairs and consecutive frame ordering. On missing/duplicate/malformed rows it fails without changing output. It reports every mutual grapple episode, equality of projected actor hotspots, repeated native animation states, move/animation-selector transitions and ordinal advances. **Hotspots are not measured feet.** The module is roster-neutral and produces no gameplay writes.
2. `cp473_native_pair_report.c` outputs a machine-readable JSON summary of any authentic native trace. The provided stock controlled-throw scenario covers 420 frames and produces 351 mutually linked stock-wrestler frames, 351 matching projected hotspots, **317 unchanged paired pose states** and **339 unchanged paired hotspots**, with 3 animation selector transitions for each participant. The native engine therefore cannot safely be treated as having a unique original 2012 sprite frame on every simulation tick. The 351 frames are the duration of a mutual native relationship, **not** proof of 351 distinct combat frames or a correct completed move.
3. `cp473_source_pair_inventory.[ch]` consumes the established, original `wf_source_anim_runtime` (CP443) bank and validates pairing for an arbitrary attacker/victim/source animation. It counts drawable complete source ordinals vs missing/placeholder frames, rejects external-opponent and invalid pair IDs, and enforces matching clip frame counts. The module is suitable for all recovered wrestler configurations and never invents a 1991 native move crosswalk. No original source-bank binary was supplied in this checkpoint, so testing uses synthetic metadata constructed in memory. The local test shim models only `wf_sa_pair_at`; GitHub CI compiles against the **actual** CP443 runtime.
4. Regression tests cover actual native stock trace, duplicate records, gaps, missing actors, rejection atomicity, positive synthetic source pairs, placeholders, malformed opponent references and mismatched pair frame counts. Local strict Clang 17 -O2 C11, ASan+UBSan and LLVM IR pass. Ghidra 12.2 structural verification workflow is committed; only claim a remote pass when GitHub completes it.

## Evidence distinctions

- `evidence/native_trace_throw_420.csv` is actual isolated CP125 native engine telemetry collected in CP472; it includes **only stock** characters, not imported Savage.
- `evidence/CP473_ACTUAL_NATIVE_TIMELINE.json` is derived by the new compiled C auditor from the genuine native stock trace.
- Source paired sprite inventory unit tests use a **synthetic in-memory source bank**. They do not authenticate the recovered original pair artwork, source frame cadence, correct foot/grip measurements or a native combat crosswalk.
- All certification flags stay false. The approved 1991 stature set, Hogan/André benchmarks, Randy Savage's initial 41% conversion, art pixels, Golden Master CP125, CP380 and Royal Rumble remain untouched. PR #37 remains draft/unmerged.

## Next acceptance target

Locate/load the genuine `SWF43ANI` source-bank file (not present in CP472), validate paired original 2012 SST/PNG frame artwork and original source clip IDs against it, then build a **reviewed** source-frame ↔ genuine native-event crosswalk. Foot and grip landmarks must be separately measured on real original sprite poses; native `sx/sy` alone are not floor coordinates. Use side-by-side actual source and ring frames as evidence before registering true wrestler-specific combat. Real impact/recovery cadence and independent native gameplay remain outstanding.

## Reproduction

Native audit on actual CP472 observation:

```
clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic source/cp473_native_pair_timeline.c source/cp473_native_pair_report.c -o /tmp/cp473-report
/tmp/cp473-report evidence/native_trace_throw_420.csv 0 2 > evidence/CP473_ACTUAL_NATIVE_TIMELINE.json
```

Local unit/sanitizer test source-bank shim is **test-only** (`source/cp473_local_runtime_shim.c`). GitHub workflows intentionally link `tools/multisource/wf_source_anim_runtime.c`, the genuine original C implementation, not the shim. Full real native engine build, selftest and framebuffer regression evidence remain retained in parent CP472; CP473 changes neither protected build nor running engine.
