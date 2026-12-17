# CP513 independent registry experiment

Follow RUNTIME.md and README.md to prepare the disposable patched native tree.
From that directory run bash "$T/test-registry.sh" with T pointing at this
directory. Tested on Linux with Clang 19, SDL2 and libpng16 development headers,
ASAN_OPTIONS=detect_leaks=0 and strict UBSan. The negative case deliberately
prints "sprite: missing independent pose".

This is a new test executable linked against native sources. It leaves the
game entry point unchanged. The first and last of 1,024 synthetic records
construct eng_obj instances in a fixture state. The test invokes eng_sprite_emit,
copies buffered records and palette to the video latch and calls draw_sprites.
The linker traps eng_ws_base. A missing pose must clear buffered output.
The stock self-test runs separately using the patched game executable.

Runtime handles depend on insertion order. Persist only person/configuration
keys. The registry owns scalar values and borrows immutable asset arrays.
The test shares two synthetic tiles. Nonzero presentation IDs and combat/AI
parameters are structural checks only. Asset existence, animation playback,
combat, paired poses, real match admission and victory remain unverified.
Never feed these handles to legacy game logic. Reconcile with the original
five late-stage archives once available. No production roster changes.
