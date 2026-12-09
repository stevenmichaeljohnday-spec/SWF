# CP353 — Savage's native 2012 flying-elbow artwork is now on the live move path
9 December 2026. Protected CP352 native starting point; original 1991 Golden Master unchanged.

## What changed in the private native engine
- Added `src/swf_native_animation.[ch]`, a reusable character-specific move-art route loaded from `data/native_animations/NN.txt`. Nonregistered characters and moves keep original rendering.
- Added `data/native_animations/12.txt`: **move 0x0C** selects **native pose 241** (2012 donor sprite 99) airborne and **pose 242** (donor sprite 100) during hit contact. Both are the EXISTING original donor tiles already converted to **41%** in the CP352 Savage package. No re-extraction, regeneration, repainting or second scaling.
- Hooked the **actual** native `eng_anim_tick` after the original ROM move-cell timeline into this pose route, retaining the original physical trajectory, collision, hit reaction, energy damage, recovery and camera. If Savage's own pose cells or the animation file are absent, execution fails closed rather than silently falling back to Mr Perfect art for this move. No changes in other character runtime routes.
- New **headless-only test setup** `SWF_TEST_SAVAGE_ELBOW=1` places Savage at native ID 12 with a downed live opponent and launches the original 0x0C move. It does **not** fabricate hits or edit the victim's HP. Test asserts actual pose241 in flight, pose242 at impact, real **17 HP loss** (106 -> 89) and natural recovery to stand.
- 121 actual native gameplay frames captured and rendered into `SWF_CP353_Savage_Native_Elbow.mp4` (57 fps). Human-reviewed native contact strip confirms elbow body art and visible hit. This is **scripted setup, authentic match mechanics**, not an organic full match and not a fully independent character.

## Validation
- Clang 17 native C engine rebuild **PASS**.
- Clang 17 portable ASan/UBSan route tests **PASS**.
- Deterministic 160-frame native elbow gameplay acceptance: **PASS** — both independent native 2012 poses, actual HP decrement and recovery.
- Stock Golden Master 1,200-frame regression digest **74c7ed06cbd31352**, unchanged.
- CP352 assets/physics/countdown carried forward unchanged.

## Outstanding
- Savage's non-elbow animation/AI/ROM template still contains `clone_of:7`. This checkpoint **does not** claim the Perfect template is removed or the whole wrestler complete.
- Only the flying-elbow art is now routed through the new independent per-character animation data system. Additional authentic actions will be migrated move-by-move using **already recovered** source frames, preserving proper opponent contact.
- Full organic match and second wrestler from the Sprite Factory remain acceptance gates.

## Native reproduction (from CP353 root)
```sh
make -B wfengine CC=clang CFLAGS='-O0 -g -Wno-unused-parameter -Wno-missing-field-initializers'
./wfengine --selftest --frames 1200
WF_NOINTRO=1 WF_W1=12 WF_CPU2=1 SWF_TEST_SAVAGE_ELBOW=1 ./wfengine --profile machoking --headless --no-front --drive idle --frames 160
clang -Wall -Wextra -Werror -std=c11 -fsanitize=address,undefined -Isrc tests/test_swf_native_animation.c src/swf_native_animation.c -o /tmp/anim-route && /tmp/anim-route
```
