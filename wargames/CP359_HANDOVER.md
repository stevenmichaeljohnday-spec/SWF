# CP359 — WarGames paced collision correction, native human-input gates, and result exit

Full integrated engine, binary, approved artwork, untouched Golden Master reference, native screenshots, logs, exact source diffs and full Python match gate are in **SWF_CP359_Consolidated_WarGames.zip** (portable delivery). GitHub contains the isolated reusable modules and review notes, not the full copyrighted asset bundle.

## Engineering changes
- New pure `wg_spread_due(frame,period)` gates the experimental `wg_spread_resolve` for an optional `WF_WG_SPREAD_PERIOD=1..120`. Skipped frames must do **no displacement**; never fall through into legacy CP354 spatial corrections. CP358 opt-in mode remains the period-1 default if the new variable is omitted. Normal WarGames and Golden Master behaviour stay unchanged.
- Native core reads `WF_WG_RESULT_EXIT=1` after a **genuine winner** and 90 result frames. A real P1 START bit (0x40) can then clear the WarGames session via `wg_live_end()` and return to existing `ENG_SCENE_GAMESELECT`. No injected winners or HP edits. Premature START cannot dismiss.
- Existing `WF_P1` input harness supplies movement/strike/grapple presses to a non-CPU human slot; optional `WF_WG_HUMAN_TRACE=1` observes actual native pad input, motion, state, and HP, without mutating gameplay.
- Corrected repeated getenv lookups flagged by Clang static analysis in the WarGames code.

## Native engine evidence (320 x 240 real renders, 10 entrants)
| Case | Outcome | Native match frame |
| --- | --- | ---: |
| CP358 no experimental spread / CPU | Dangerous Alliance | 7320 |
| CP357 smart camera, no experimental spread / CPU | Sting's Squadron | 1705 |
| CP359 period 4 + smart camera / CPU | Sting's Squadron | 4304 |
| Human scripted P1, no experimental spread | Dangerous Alliance victory (human team loses) | 7990 |
| Human scripted P1, period 4, seed 6 | Sting's Squadron victory (human team wins) | 4986 |
| Human scripted P1, period 4, seed 3 | Dangerous Alliance victory (human team loses) | 5324 |
| Human P1 + real winner + START | Native Game Select at frame 5200, WarGames inactive | 5200 |
| START before winner | Remains in match; no result exit | verified |
| Original period-1 experimental spread + smart camera, seed 4 | **Still no winner through 12000 frames** | BLOCKED |

All positive cases are genuine native replays; the result-exit test logs `WG_RESULT_EXIT frame=5200 winner=0 scene=1 active=0`. Player-input cases recorded 207 non-CPU pad-input frames (209 with result START) and observable physical displacement. **Human team result does not imply the human avatar delivered the deciding blow.**

## Quality and limitations
- Clang 17 build and unchanged Golden Master 1200-frame digest: `74c7ed06cbd31352`.
- LLVM ASan/UBSan module tests (including new CP359 result-exit policy) PASS.
- Clang static analyser over spatial and live WarGames modules: zero warnings.
- A separate eight-seed exploratory CPU matrix: only 3/8 wins within 12000 frames with period-4 spacing, vs 2/8 using the smart camera alone. **Neither mode is approved for unconditional promotion.**
- Visual clustering, extended match reliability, historical wrestler assets, final multi-federation mode menu and full post-result replay transitions remain outstanding.
- CLAM was not installed or used; no CLAM verification is claimed.

## Native integration points
Use the full CP359 ZIP's source and patch files for authoritative integration. Add `src/wg_result_exit.[ch]`; incorporate `wg_spread_due` into the existing CP358 `src/wg_spread.[ch]`. In `wg_live_begin()` parse period once; in `wg_live_finish_frame()` run the experimental spread solver only when due, without replacing it with CP354 on skipped frames. Preserve the CP358 legacy solver in the other branch. Add `wg_live_end()` to disable session overlay and reset all entrants. In `core.c`, after a real 90-frame result, allow a guarded P1 START to set `ENG_SCENE_GAMESELECT`, not earlier. Test opt-in with `WF_WG_RESULT_EXIT=1`. No changes to Golden Master result flow.

CI policy test: `clang -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined -Iwargames wargames/wg_result_exit.c tests/test_wg_result_exit.c -o /tmp/swf359 && /tmp/swf359`.
Full native gate from ZIP: `python3 tools/cp359_acceptance_gate.py`.
