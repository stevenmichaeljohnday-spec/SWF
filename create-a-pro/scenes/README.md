# CP383 — Superstars-inspired scene architecture

**Status: isolated C11 research kernel, not gameplay integration.** Accepted CP380 Arcade/Golden Master untouched; PR remains draft.

- Reusable frame/timeline dispatcher with callback-driven camera cuts, movement, prop activation, captions and scene transitions.
- Seven *schematic* sequence definitions: WrestleMania III and VI ring carts; alternate entrance ramp; backstage; ambulance environment; Buried Alive environment; DiBiase/André/Virgil Universe cutscene.
- Cart movement is continuous logical-coordinate interpolation between keyframes. Venue dimensions, cart artwork and timings are examples, **not original WrestleMania measurements**.
- Validates sequence ordering, frame bounds, action/viewport types, cart IDs, dialogue references and arithmetic overflow.
- Build from this directory with `make test`; Clang 17 C11, `-Wall -Wextra -Werror -pedantic`, AddressSanitizer + UndefinedBehaviorSanitizer passed, and separate Clang -O2 build passed.
- Native baseline regression, run separately against preserved CP380 engine: 1,200-frame digest `74c7ed06cbd31352` (unchanged).

**Not certified:** recovered Superstars ring-cart sprites or cutscenes; native renderer output; animations/actor likeness; ambulance/Buried Alive match rules; contact/collision; gameplay; audio; screen-to-screen visual continuity. The 1989 WWF Superstars advertisement is a historical visual *reference*, not proof those assets are contained in the Basic Fun donor files.

## Proposed integration seam (not executed)
The existing native `scene.h` uses `eng_scene_ops` begin/update/draw callback registration. A future adapter can run `swf_scene_advance` in update, supply an asset-provenance manifest and transform cue callbacks to verified sprites, captions and camera commands. Register only **new** scene IDs; do not change approved Arcade/Game Select/Universe IDs or the original Royal Rumble.

## Required before release
1. Verify source tiles and palette mappings from Superstars donor or draw approved original-style assets.
2. Render genuine native SDL frames including backgrounds, carts, actors, transitions and contact.
3. Verify visual timing and completeness with actual recorded frames; collision/interaction and match-mode rules separately.
4. Obtain creative approval for historically specific entrance and Universe cinematics.

The full CP383 ZIP also contains timeline trace CSV, additional test harness, LLVM IR and the consolidated CP381–382 research records. No protected original ROMs or donor ROM payloads were uploaded to GitHub.
