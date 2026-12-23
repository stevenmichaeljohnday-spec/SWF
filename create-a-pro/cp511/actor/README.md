# CP511 WIP — actor-following native artwork observer and approved dual moveset

**Engineering level: tested development integration, NOT playable wrestler delivery.**

## Completed

- Added an opt-in, disposable-stage-only `--factory-actor-sequence DIR OUTDIR N` to the authentic native engine's headless driver. The engine advances real frames and paints the native arena; the new observer reads actual `eng_state.obj[0]` and `obj[2]` screen coordinates, gates on active/in-ring, visible, nonqueued wrestlers, and composites approved unchanged RGBA art with full colour depth.
- Observer uses center-bottom artwork anchors, the engine's bottom-up Y projection and stable world depth ordering. The original `eng_state` is **never mutated**. It samples during the native simulation loop, not a synthetic sprite-position timeline.
- Added an explicitly symbolic, engine-agnostic common moveset specification with four grapples per wrestler and finisher references to an existing slot. Savage: Diving Elbow Drop (aerial). Bulldog: Running Powerslam (fourth grapple). Bulldog's other three grapples: Piledriver, Gorilla Press Slam, Delayed Vertical Suplex. Standing headbutt approved. Other assigned slots are in the source; undecided slots remain NULL rather than fabricated.
- Clang/LLVM compile, ASan/UBSan tests, real `engine.h` ABI compatibility, full native rebuild, and native 1,200-frame Golden Master regression digest `74c7ed06cbd31352` passed locally. A native scripted test captured actor movement (Savage X=96 at frame 1, X=160 at frame 41); one character is culled when no longer in an eligible pose. Native startup independently logs both finisher designations with `execution=NOT_WIRED`.
- Applying `apply_native_actor_observer.py` after prior CP511 factory and RGBA scripts to a clean original `native/src/main.c` was successfully tested. Source and approved assets were not reauthored.

## Critical limitations

- **Not independent playable Savage/Bulldog slots**: this diagnostic overlays existing engine actor slots 0 and 2. Their real combat identity still belongs to the stock wrestlers. No misleading claims of new slot gameplay.
- **Not completed animations**: only approved idle/stance artwork is loaded. Native actor motion follows real screen positions but poses do not yet follow the engine's animation frame, nor does a character-specific move dispatch fire.
- **Not final depth composition**: blending happens after native rasterisation. Stock wrestler bodies remain visible underneath when poses overlap, and native rope/depth occlusion is not fully integrated; visuals are **inspection-only**.
- **Finisher routes are declared, not executed**. The delayed vertical suplex still requires a new suspension animation phase. RetroMania running powerslam is available as a donor basis but pairing and timings require verification before release.
- Existing Ghidra CI checked earlier structural interfaces. No new Ghidra disassembly or reverse-engineering pass was performed for this observer.
- No modifications to protected Golden Master, CP380 or Royal Rumble and no donor workstream reopened. CP511 remains WIP.

## Source dependencies

Existing branch head before this change: `54a54a5c48033d28c3b6da913949611a30595a28`.
Existing paths: `create-a-pro/cp511/factory`, `create-a-pro/cp511/rgba`.
Existing GitHub development branch: `cp381-create-a-pro`, PR #37 (draft).

## Restore / reproduce

1. Extract `SWF Golden Master.zip` into a disposable native worktree. Keep protected archives immutable.
2. Apply `python3 create-a-pro/cp511/factory/apply_native_factory_probe.py WORKTREE/native`.
3. Apply `python3 create-a-pro/cp511/rgba/apply_native_rgba_preview.py WORKTREE/native`.
4. Apply `python3 create-a-pro/cp511/actor/apply_native_actor_observer.py WORKTREE/native`.
5. Compile using the previously validated native build command with Clang and SDL2, libpng. New `src/*.c` files are included automatically. Example:
   `clang -O0 -g0 -w -I/SDL_PARENT -I/SDL_PARENT/SDL2 -Isrc -o buildcp/wfengine-actor src/*.c src/vendor/*.c tools/*.c -lm -lpng /usr/lib/x86_64-linux-gnu/libSDL2-2.0.so.0`
6. Run `./buildcp/wfengine-actor --selftest --frames 1200`; check `74c7ed06cbd31352`.
7. From native worktree: `WF_P1='0-130:1,131-200:0,220-270:2' WF_P2='0-110:2,111-190:0,220-270:1' ./buildcp/wfengine-actor --headless --no-front --drive script --frames 360 --factory-actor-sequence /PATH/TO/ASSETS_PARENT /PATH/TO/OUTPUT_DIR 40`. Assets dir must contain `assets/savage.png` and `assets/bulldog.png`.
8. `sh create-a-pro/cp511/actor/tests/run_repo_ci.sh` (independent repository fixture) and `sh create-a-pro/cp511/actor/tests/run_ci.sh WORKTREE/native` (actual native headers).

The included visual contact sheet is from a real match simulation but **not evidence of playable, newly selectable characters**. The two images are diagnostic render replacements, not independently animated new actors.
