# CP513 strike-only native execution

This is an independent reconstruction against the verified CP512 snapshot.
The original five late-stage archives remain unreconciled. Use the existing
private runtime described in RUNTIME.md. Start with a fresh copy of the
master's native directory, not a previously patched tree. On Linux with
Clang, SDL2 and libpng development headers available, set T to this directory
and run from the copy:

    ASAN_OPTIONS=detect_leaks=0 CC=clang bash "$T/test-live.sh" /path/to/runtime/native

The script applies all four patches and compiles the full engine. It compares
the unmodified stock self-test output with baseline.txt. In a second link it
instruments eng_ws_base itself to abort on any call, including package-local
calls. The live executable runs with only base.pak and gfx.pak linked into
an isolated working directory. These shared packs include generic tables,
animation data and graphics. Individual wrestler packages are absent.

swf_live_singles validates policy keys, stages IDs, and seats two independent
actors without calling the clone-based constructor. Keep the registry order
fixed for the life of the match. swf_step binds the match during eng_update
only, outside the byte-hashed state. Do not serialize handles as permanent
identity. Save/load and hot-swapping registries are not supported. The AI
uses per-actor distance and attack intervals. Strike IDs select existing
shared jab and kick handlers. Normal animation, contact, reaction and damage
drain run inside the native update. No test code writes damage or HP after
admission. The engine's automatic tie-up is excluded for independent actors
pending paired definitions. This limits the demonstrated move set.

The test renderer deliberately maps an explicit allowlist of observed poses
to one synthetic tile per identity. It rejects other poses. Pixel checks
exercise native sprite dispatch, not authenticated wrestler art. No selection
screen, portrait, match resolution, victory, complete AI, mixed roster,
other modes or Savage visual acceptance is claimed. The earlier lineup and
registry tests are separate staging experiments. This patch does not remove
legacy clone support. Never enable these fixtures in an accepted build.

Observed results on Clang 19 with ASan and strict UBSan, leak detection disabled:
stock 74c7ed06cbd31352. In both seat orders, person 2 lost 18 HP and person 1
lost zero. With person 1's cadence changed from 44 to 64, person 1 lost 30 HP
and person 2 lost zero. Each run checked both identity colours within their
respective 16x16 emitted rectangles on 1,200 frames. A center-pixel-only
assertion failed during development. The final check requires at least one
matching pixel per rectangle, not full visibility or visual approval.
