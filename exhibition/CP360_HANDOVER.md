# CP360 — Exhibition infrastructure engineering handover

**Date:** 10 December 2026. **Authoritative artifact:** SWF_CP360_Consolidated_Exhibition.zip, complete Linux/Clang native engine, sources, tests, data and unaltered native video captures. This branch holds reusable code and specifications; it does not redistribute game artwork or the entire engine.

## Changes implemented in the complete portable checkpoint

- New opt-in native top-level Mode selector, `ENG_SCENE_MODEHUB=10`: ARCADE delegates to original ROM-derived Game Select, EXHIBITION launches an independent match-type selector. `WF_EX_MENU=1` enables the mode selector; omit to preserve the original front-end.
- Independent `ENG_SCENE_EXHIBITION=9` with Tag Team as default foundational Exhibition match, Royal Rumble and WarGames as additional match types.
- Tag Team directly opens Select Players. Royal Rumble first opens one centred variant tile, then the original Select Players in Rumble mode. WarGames first opens two visible variants (generic WarGames on the left, WrestleWar 1991 on right), then the original Select Players and the existing native WarGames engine.
- Four slots are reserved for WarGames. The 1988 What If and WWF/WCW Invasion are hidden, unselectable and not unlockable pending future approvals.
- Pure `ex_nav.[ch]` is the only source of truth for input-edge navigation, visible variants, mode selection, and preserved result-return context. The native Exhibition scene delegates to it.
- WarGames now recognises an Exhibition-origin match through an optional entrypoint and the CP359 genuine-winner START-exit route targets the originating Exhibition variant. The original CP359 Game Select return remains in place for matches not launched from Exhibition. Neither the win nor the match result is ever manufactured.
- Back (button 2) navigates from WarGames/Rumble variant -> Exhibition match type -> Mode selector.
- All screens render at native 320 x 240, but the graphics are strictly **provisional diagnostic placeholders**, not approved finished artwork. The separate graphics workstream specification is committed in this branch and included in the ZIP.

## Tests and evidence

- `make CC=clang ex360test` with AddressSanitizer and UndefinedBehaviorSanitizer **PASS**.
- `make CC=clang regress`: original Golden Master digest `74c7ed06cbd31352`, **unchanged**.
- `python3 tools/cp360_acceptance_gate.py`: **12/12** genuinely executed native interface scenarios PASS, including Arcade route, Exhibition/Mode return, Tag and Rumble Select Players, WarGames variant selection, WarGames Select Players and live match startup.
- Earlier inherited CP349/351–359 targeted tests: pass; slow grapple integration test was not part of the 12-scenario acceptance gate.
- Clang static analyser on changed Exhibition modules: zero reported findings. CLAM was not installed or used.
- The full portable bundle includes the native executable, replay logs and 320 x 240 screenshots. Screenshots show real scene selection, and one WarGames match-start screenshot shows actual in-engine wrestlers.

## Explicit blockers / not complete

1. **End-to-end Exhibition-launched genuine match victory -> result -> variant-selection return has not yet passed a native full-match replay.** The return policy passes pure state tests, and existing CP359 WarGames victory/exit fixtures were already tested separately.
2. An extended Exhibition-origin WarGames replay produced a rendered frame with the arena visible but wrestlers absent. This is a **visual acceptance failure** requiring investigation, not an accepted full gameplay pass.
3. The WrestleWar 1991 tile is presently a **selection label** leading to the established WarGames engine, not proof of a fully accurate 1991 event roster, arena or rules.
4. The generic WarGames five-wrestler custom team builder is not finished. Tag/Rumble generic post-match return still needs to use the shared origin context.
5. The approved Royal Rumble 1988–2001 logo collage, original arcade match-title isolation, generic WarGames artwork and WrestleWar 1991 graphic are separate creative deliverables. No user-approved artwork is substituted by a placeholder.
6. CP358/359 optional spacing still needs broader match completion and camera/cluster visual acceptance.

## Integration files in portable artifact

`src/ex_nav.[ch]`, `src/exhibition.[ch]`, `src/modehub.c`, updated `src/scene.[ch]`, `src/core.c`, `src/wg_live.c`, `src/rumble.c`, `src/charselect.c`, `src/render.c`, `src/main.c`, new `tools/cp360_acceptance_gate.py` and `development/CP360_Exhibition_Graphics/WORKSTREAM.md`. The test-only `WF_EX_TEST_SKIP_SELECT=1` launches direct gameplay; normal UI ALWAYS passes through the native Select Players scene.

**Protected Golden Master is not modified. No final art has been approved.**
