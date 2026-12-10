# CP371 — Human-port native Arcade tournament acceptance

Date: 10 December 2026. Parent: CP370. **Single workstream: Arcade player input, no expansion to other modes.**

Native cumulative package: **SWF_CP371_Arcade_Human_Input_Acceptance.zip** in the project conversation; the repository itself holds engineering notes, not the full approximately 207 MB ZIP.

## Implemented

- `--drive arcade-human` drives actual Player 1 direction and attack **button bits** in native tournament matches. It confirms the selected historical entrant's actual gamepad port on either side of the ring. It only presses B1 on tournament menus and never writes HP, damage, pin, referee state, result flags, title winners or bracket data.

- An Arcade-only native human-pad trace records live controlled object, CPU flag, directional/attack input, changed coordinates and animation state. It does not alter gameplay.

- Complete `arc371native` acceptance runner checks launch -> correct selected entrant on actual native port -> actual movement/attacks -> organically concluded native verdict -> exactly 90 frame result pose -> one-time bracket commit -> tournament terminal state. Bouts not involving the selected entrant remain CPU versus CPU.

## Verified complete tournaments, optimized and debug Clang builds

| Arcade path | Live bouts | Native final state |

| --- | ---: | --- |

| IC 1990, Tito Santana selected left | 5 | unresolved/no champion due to naturally occurring draw vacancies |

| IC 1990, Akeem selected right | 5 | Brutus Beefcake champion |

| WM IV 1988, Hulk Hogan selected (bye, later match) | 12 | André the Giant champion |

These are **actual native simulation outcomes** and NOT forced historical winners. The test driver is scripted (legal pad inputs), **not** a physical human-controller verification or an advanced human player AI.

## Regression and visual

- Clang 17 `-O0` and optimized `-O2` native builds PASS. The delivered executable is `-O2`.

- `arc371native` 3/3 end-to-end. CP365/CP366/CP368, CP370 8-case suite, Exhibition/hub/approved PNG, CP362/363 targeted WarGames tests pass. Isolated C tests are LLVM ASan/UBSan as applicable.

- Golden Master original 1,200-frame digest unchanged: **`74c7ed06cbd31352`**.

- Actual 320x240 native gameplay and tournament terminal screens visually inspected. **Stock recycled wrestler graphics and stock BUY-IN/INSERT COIN HUD prompts are still visible**; historical sprite/HUD presentation NOT accepted.

- ZIP CRC verified: **2,952** entries; **2,938** inherited; exactly **three** inherited modified (`src/main.c`, `Makefile`, optimized `wfengine`); **14** new files; no other inherited changes.

- ZIP SHA-256: `104130370236c756fe1d1edd0f7c3391fef709ad8d5e8868b430d489ba876277`.

## Open

Physical human-controller full playthrough and human championship win; historical wrestler identity graphics/portrait HUD, approved bracket assets/film/audio and on-disk save remain unverified. WarGames stall/clipping and global menu soundtrack are unchanged separate issues. CLAM unavailable locally.

Reproduce from extracted ZIP: `cd CP366_Engine && make CC=clang arc371native`; see `development/CP371_Arcade_Human_Input/ACCEPTANCE.md`.