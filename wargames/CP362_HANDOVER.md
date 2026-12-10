# CP362 — WarGames genuine Exhibition result return and invalid-link diagnostics

**Base:** CP361 native four-pillar engine. **Portable source of truth:** `SWF_CP362_Consolidated_WarGames.zip` (complete native engine, build/assets, exact unified native integration patch, native 320×240 screenshots, six-case replay logs, Clang/LLVM evidence and all inherited checkpoints). SHA-256: `b61caa7a1824f648bb90ab764ee7d8904c1f0cd109fa6a210087da87b4419393`. This GitHub branch holds the reusable independent C modules, isolated tests, and handover; the full engine integration lives in that ZIP.

## Reproduced and delivered

- **Genuine successful CP361→Exhibition→WrestleWar ’91→WarGames→victory→Exhibition route**, using native ten-entrant CPU combat without outcome injection. Dangerous Alliance wins at frame **6932**, START at frame **7200**, resulting in `WG_RESULT_EXIT frame=7200 winner=1 scene=9 active=0` and `EX_BEGIN frame=7201 page=1 type=2 variant=1`. The native pixels confirm the WrestleWar ’91 selection tile remains focused. Selecting left and confirming launches a fresh generic WarGames instance; `WG_BEGIN` appears twice in one native process with real rendered wrestlers on the second match.
- CP361 long-run failure has a concrete cross-ring stranded grapple. Native trace: slot 0 remains reciprocally linked to held slot 2 while separated across rings (x577 versus x396), with stock 0xFF held state never completing. With **opt-in** `WF_WG_LINK_GUARD=1`, the pure `wg_link_guard_probe` requires 90 consecutive frames of reciprocal active holding in incompatible rings or separated beyond 96x56 pixels before engine integration breaks the invalid links and wakes only the held actor through normal GETUP. Native case reproduced `WG_RELEASE_INVALID_PAIR frame=3374 first=0 second=2 dx=181 dy=7`. **No artificial damage, health, KO, finish, win, or camera teleport.**
- `wg_progress` is **passive diagnostic only** under `WF_WG_PROGRESS_TRACE=1`, counting unchanged aggregate HP after all ten have entered. Seed 6 logs `WG_PROGRESS_STALL frame=8301 hp=1671 idle=1800`. Match still fails to finish by frame 10000. Other seeds and configurations also stall; do not claim universal resolution.

## Actual verification

- Clang full native rebuild, new two module tests and inherited unit tests: **PASS**, including CP359 result-exit, CP358 spreading, CP357 camera, CP356 identity, CP355 pair + both-team winner, CP354 spatial, CP353 crossing, CP360 Exhibition and CP361 four-pillar navigation.
- LLVM ASan/UBSan on isolated module and inherited tests: **PASS**.
- 1200-frame Golden Master regression digest **unchanged** `74c7ed06cbd31352`.
- Clang static analyzer of the two new spatial/progress modules: **zero findings**.
- `python3 tools/cp362_acceptance_gate.py`: **6/6 genuine native cases**, with actual 320×240 captures and logs: win, premature START ignored, matched historical tile after result, fresh generic WarGames restart, invalid cross-ring pair released, unchanged-health stall diagnosed. Winner, selected return and restarted game imagery inspected.
- CLAM was not installed; no CLAM result is claimed.

## Non-acceptance / boundaries

- The full match-to-menu replay used `WF_EX_TEST_SKIP_SELECT=1` in its **test fixture only**: it bypasses portrait selection but exercises live four-pillar navigation, actual Exhibition selection, native fight and result. The normal Select Players route was verified separately in CP361; one uninterrupted real Select Players→winner→return replay is still pending.
- The invalid-pair repair remains opt-in and **does not guarantee finishing**: seed 0 released its stranded grapple but had no winner by 9000 frames. Seed 6 remained in a no-damage stall through frame 10000.
- WrestleWar ’91 tile does **not yet imply authentic 1991 roster, venue, attire, PPV match scripting or historical verification**. Final imagery remains independent and awaits creative approval. Original WrestleFest still enters its verified Game Select; any original loading/attract transition beyond it is not accepted.
- Keep draft; no merge and no promotion of experimental guard to default. Next: investigate sustained no-progress states and widen native seed acceptance.

**Native code locations in ZIP:** `src/wg_link_guard.[ch]`, `src/wg_progress.[ch]`, `src/wg_live.c`, `Makefile`, `tools/cp362_acceptance_gate.py`, `development/CP362_WarGames/patch/CP362_native.patch`, `development/CP362_WarGames/evidence/*`.

**Commands:** `make CC=clang wg362test wg362progress regress` and `python3 tools/cp362_acceptance_gate.py`.