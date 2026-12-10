# CP357 — WarGames combat camera engineering
Based on the CP356 consolidated native checkpoint (10 December 2026). This branch contains the pure camera module, isolated tests and integration guidance; the full modified native source, binary, art and authentic rendered captures are in the consolidated CP357 ZIP.

## Integration
Copy `wargames/wg_camera.h` and `wargames/wg_camera.c` into native `src/`. Add `#include "wg_camera.h"` to native `src/wg_live.c`. In `wg_live_camera()`, preserve the exact CP356 centroid camera as the default, then when `WF_WG_CAMERA_SMART=1` construct `wg_camera_actor a[ENG_MAX_OBJS]` from bound active entrants, excluding entering and `transit`; set state=2 for paired or committed moves, state=1 otherwise. Call `wg_camera_choose(a, ENG_MAX_OBJS, st->cam_x, 320, 1120, 4)` and apply `.target_x`, keeping cam_y=200. Add `src/wg_camera.c` to the WarGames test link recipes that compile `wg_live.c`. The complete integration patch is in the CP357 consolidated ZIP.

## Tests and native evidence
- Clang native full build PASS, 1200-frame protected Golden Master regression digest remains `74c7ed06cbd31352`.
- Clang ASan+UBSan camera tests PASS for ring preference, linked grapple weighting, empty arena, hysteresis, and bounds. All inherited CP351/353/354/355/356 targeted tests PASS.
- CP356 default team-1 outcome independently reproduced with classic CP356 camera: Dangerous Alliance, frame 7320, full native capture.
- New smart camera opt-in and real 10-entrant combat: Sting’s Squadron, `SWF_TEST_SEED=4`, frame 1705, full native capture.
- Smart camera changes match dynamics and is NOT approved as the unconditional default; seed-independent outcome duration and human-controlled outcomes remain unverified.
- Visual observation still shows crowded sprites and high-ring clustering. No claim of full crowding/camera artistic sign-off.
- Golden Master source/reference archive was not changed.

Run native: `make CC=clang wfengine regress wg357test`.
Real match fixture: `WF_WARGAMES=1 WF_WARGAMES_CPU=1 WF_WG_10=1 WF_WG_FAST=1 WF_SEATED=1 WF_NOINTRO=1 WF_WG_TRACE=1 ./wfengine --no-front --headless --drive idle --frames 8000 --shot /tmp/check.png`.
Set `WF_WG_CAMERA_SMART=1 SWF_TEST_SEED=4` to exercise the new camera and team-0 victory.
