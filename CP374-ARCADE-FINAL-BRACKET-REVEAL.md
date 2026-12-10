# CP374 — Native Arcade completed-bracket reveal before approved championship art

**10 December 2026**. Parent: CP373. Focus limited to Arcade tournament terminal presentation; Golden Master protected. Native cumulative archive `SWF_CP374_Arcade_Complete_Bracket_Reveal.zip` is delivered in ChatGPT, **not hosted in the GitHub repository**.

## Implementation

- After a **real** native final result, the existing 90-frame winning pose and one-time bracket ticket commit remain intact. At the tournament terminal frame, CP374 shows the **complete result-driven CP372 bracket** for exactly **180 native frames**, then automatically transitions to the corresponding **exact approved CP373 winner-specific PNG**.

- Added pure read-only timing helper `swf_arcade_finale.c/.h`; modified `swf_arcade_preview.c` to draw complete bracket (focus=-1) until phase switches to the approved card. These changes do **not** modify wrestling combat, match outcomes, player identities, bracket state, modes or historical art. No synthetic winner supplied.

- The native timeline emits `ARCADE_COMPLETE_BRACKET` and `ARCADE_CHAMPION_CARD` tracing, permitting frame-exact acceptance. 22 existing approved champion assets remain unchanged. No-champion/vacant terminal policy is intentionally not guessed; existing fallback remains.

## Actual native acceptance

- Native CPU IC Title 1990 champion was **Akeem** (entrant 1, terminal frame **40893**): full bracket captured at **40943**, approved winner artwork at **41103**; champion switch at **41073**.

- Native CPU WM IV champion was **Hulk Hogan** (entrant 0, terminal frame **74694**): full bracket captured at **74744**, approved artwork at **74904**; switch at **74874**.

- `make CC=clang arc374native`: passes both real complete native tournaments, validates exactly **180** frames between real bracket and card, records genuine screenshots/traces, and checks sampled card pixels and approved file SHA-256. No referee, damage, winner, clock or bracket overrides.

- `make CC=clang arc374test`: LLVM ASan/UBSan timing boundaries pass. Inherited CP373 22 image cases/CP372 bracket tests, CP368/370/365/366, CP367 UI/Exhibition and targeted CP362/363 WarGames regression targets PASS; CP371 full simulated human-pad tournament acceptance 3/3 PASS.

- Clang native executable built; genuine 320×240 completed bracket screens for both events visually inspected. Golden Master digest stays **`74c7ed06cbd31352`** for 1,200 frames.

- Cumulative ZIP verified: **3,013 entries**, **3,001 inherited**, **3 intentionally altered inherited files**, **12 added files**, **2,998 inherited entries byte-identical by CRC and length**. SHA-256 `483f73589cd24de7ff5f10445427829ec9ff1e13ed187597e0919ba71ce0d8c8`.

## Still open

- Final approved bracket cinematics/film, transitions, soundtrack, detailed artistic composition, policy for naturally unclaimed title, persistent saves and physical human-controller playthrough. No unrelated mode changed.

- Historical wrestler sprites remain explicitly deferred to Sprite Factory; recycled bodies are accepted for current Arcade testing. CLAM not installed locally.

Reproduce from cumulative native archive: `cd CP366_Engine && make CC=clang arc374test arc374native`.