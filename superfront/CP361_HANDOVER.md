# CP361 — Four Pillars engineering handover

**Checkpoint date:** 2026-12-10. **Authoritative native delivery:** `SWF_CP361_Consolidated_Four_Pillars.zip` (180 MB, 3,036 archived entries, verified `unzip -tq`; SHA-256 `fd9c1405a91f635eb2596f21b453c32f1de757e85e2bc45cece843ef6a9c6e3a`). The ZIP includes the complete runnable native engine, not merely the isolated GitHub code.

## Implemented in native C engine

1. New root scene ID 11 `ENG_SCENE_SWF_HUB` with exact 2×2 geometry: top-left WrestleFest, top-right Universe, bottom-left Exhibition, bottom-right Titan Towers. Native 320×240 drawing and D-pad/B1/START edge navigation.
2. WrestleFest enters **unchanged original GAME SELECT**, not CP360's interim selector. An attempted ATTRACT entry rendered entirely black and failed visual review, so it was rejected before delivery.
3. Universe (scene 12) and Titan Towers (scene 13) are independently registered placeholder scenes with Back controls. They are not functioning historical Story Mode/factory tools.
4. Exhibition (scene 9) retains CP360 Tag Team / Royal Rumble / WarGames type and variant flow. Its Back destination now tracks whether it was entered from the four-pillar root or the retained CP360 two-item diagnostic mode picker.
5. Normal interactive front startup uses the new root. `WF_FRONT=super` and `WF_SWF_HUB=1` force it for automated tests. `WF_FRONT=modehub` preserves the old two-option diagnostic; `WF_FRONT=gameselect`, `--no-front`, and the original headless selftest remain supported.
6. Complete native integration changes: `src/scene.[ch]`, `src/main.c`, `src/render.c`, `src/exhibition.[ch]`, `src/modehub.c`, plus new `src/swf_hub_nav.[ch]` and `src/swf_hub.[ch]`. Exact unified diff is `development/CP361_Super_Hub/patch/CP361_native.patch` within the ZIP. This GitHub branch carries reusable individual new modules, standalone test and review notes, not the whole native integration or protected assets.

## Acceptance evidence

- Clang/LLVM native build: **PASS**.
- `swf361test` ASan + UBSan: **PASS**.
- Inherited `ex360test`, `wg359test`, `wg358test`, `wg357test`, `wg356test`, `wg355test`, `wg354test`, `wg353policy`: **PASS**.
- Original Golden Master 1,200-frame digest: **unchanged** `74c7ed06cbd31352`.
- `tools/cp360_acceptance_gate.py`: **12/12 native scenarios PASS**.
- `tools/cp361_acceptance_gate.py`: **16/16 native scenarios PASS**, actual 320×240 screenshots with selected-tile pixel comparison and genuine WarGames start through four-pillar routing.
- Clang static analyser on new/changed menu modules: **0 reported findings**.
- Native Exhibition→WarGames at frame 2,400 visually shows wrestlers and fighting.
- Long native Exhibition→WarGames runs through 15,000 frames and seeded 8,000 frames **did not produce a genuine match winner**. The complete winning-result→Exhibition-return path is **NOT verified**. Earlier CP360 empty-wrestler-frame issue did not reproduce in these selected later captures, but has not been systematically eliminated.
- CLAM was not available or used.

## Outstanding

- Full WarGames end-to-end live victory/result-return, long-match deadlock and occasional missing-sprite acceptance.
- Functional Universe Story Mode and Titan Towers settings/sprite/arena factories. Only safe native menu scaffolds exist.
- Historical WrestleWar 1991 configuration; generic WarGames team builder; full Tag/Rumble post-result routing.
- Standalone user-approved visual artwork in a separate `superfront/GRAPHICS_WORKSTREAM.md` workstream. Current shapes/text are intentionally temporary.

**Do not merge as finished gameplay:** keep draft until long-match checks and final visual approval.
