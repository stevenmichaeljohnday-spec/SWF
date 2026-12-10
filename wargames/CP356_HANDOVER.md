# CP356 — WarGames victory team identity
Native consolidated engine baseline: CP355A. The GitHub branch stores the reusable CP356 identity/overlay source and isolated test; the complete native SDL engine, licensed/donor art and compiled package remain in the downloadable CP356 ZIP.

## Native integration
- Add `wg_identity.[ch]` from this branch to `src/` (native build uses `src/*.c` automatically).
- In `wg_hud.c`, include `wg_identity.h`; replace existing `team_label()` body with `return wg_identity_name(n);`.
- In the genuine winner overlay after `wg_live_winning_team(st)>=0`, call `wg_identity_draw_logo(p,pitch,w,h,winner,w/2,67,170,91)`. If it returns 0, show `wg_font_draw_fit(p,pitch,w,h,w/2,137,230,wg_identity_name(winner))`; draw existing `WINS` at y=164.
- Put the two resized approved transparent PNGs (`stings_squadron.png` and `dangerous_alliance.png`) in `data/wargames/`. Original full-resolution approved sources remain in consolidated ZIP.
- Existing `match_beyond.png` is byte-for-byte protected (SHA256 bae975645b24adcbc89e3887eeebdd6f6ed5580581fe606b6bf9278ef02ae928).
- Custom Exhibition team env variables `WF_WG_TEAM_A` and `WF_WG_TEAM_B` always suppress preset logos, falling back to the accepted native bitmap font.

## Verification (local native consolidated build)
- LLVM/Clang 17 build and 1200-frame Golden Master regression: PASS, digest `74c7ed06cbd31352`.
- Clang ASan/UBSan identity tests and inherited CP349–CP355 isolated policy/integration tests: PASS.
- Real CPU-only WarGames win after 10 entrants, Dangerous Alliance: frame 7320 (default seed; 8000-frame capture).
- Real CPU-only WarGames win after 10 entrants, Sting's Squadron: frame 1705 (`SWF_TEST_SEED=4`; 11000-frame capture).
- Custom winner name `WF_WG_TEAM_B="CUSTOM FIVE"` visibly rendered in real native capture; no preset logo.
- No claim yet for human-controlled outcomes, cross-ring throws in these victory replays or accepted crowded sprite composition. Visual clustering/camera remain active work.

Pure fixture: `clang -std=c11 -O1 -g -fsanitize=address,undefined -Iwargames wargames/wg_identity.c tests/test_wg_identity.c -o /tmp/wg_identity_test` (integration include `wf.h` must come from native source tree). Run `make CC=clang wg356test` in consolidated package.
