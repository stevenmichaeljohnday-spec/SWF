# CP513 restoration experiment, 17 December 2026

Base e9a6160. PR 37 head 8b763c3 is an ancestor. The accepted source snapshot
3ebe3d0 differs from the migration tip only in instructions and documentation.
Keep both archives pristine. Run verify.py with Python 3.10+ from the private
directory holding the six parts, their concatenation master.zip, and the CP513 ZIP.

Extract master.zip and copy native/ to a disposable work directory. Extract the
CP513 inner parent-free ZIP separately. Set T to the absolute path of this
directory. Install Clang, SDL2 development headers, libpng and compiler-rt.

From the inner constructor copy run

    export ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1
    patch -p1 < "$T/reserved.patch"
    for t in test.c "$T/reserved.c"; do
        clang -std=c11 -I. -Wall -Wextra -Werror -fsanitize=address,undefined wrestler_factory.c "$t" -o check && ./check || exit 1
    done

From the native working copy run

    cp "$T"/independent.* src/
    patch -p1 < "$T/sprite.patch"
    make -B CC=clang CFLAGS="-O0 -g -fsanitize=address,undefined"
    clang -std=gnu11 -g -Isrc $(sdl2-config --cflags) -ffunction-sections -fdata-sections -fsanitize=address,undefined "$T/probe.c" -Wl,--gc-sections -lm -o probe
    ./probe
    ./wfengine --selftest --frames 1200

Clang 19.1.7, SDL2 2.32.4 on Debian 13. Leak detection disabled under ptrace.
The probe calls the palette planner and record emitter directly, uses the
native memory map and draw_sprites, and stubs table registration and base
lookup. It bypasses match initialization. Two 16x16 synthetic tiles with a
transparent corner were checked visually and by pixel assertions. An earlier
probe had invalid intermediate pointer arithmetic, corrected before rerun
with UBSan halt enabled. Both engine builds stop at missing fg0.png without
gfx.pak. No digest, original-roster regression, gameplay or artistic acceptance.

The isolated constructor patch protects reserved IDs within the old 27-slot
experiment. The renderer experiment instead uses temporary IDs >=44 to avoid
legacy row collisions. These are separate experiments. No match binding yet.
The resolver must provide stable, preloaded tiles and 16 pens throughout a
frame. Tile ownership, bank restoration across roster changes, mixed pairs,
victory, portraits, AI and registration at capacity still require integration.
Do not route unregistered 12–38 IDs through legacy package.c, which maps
unknown IDs to 0. Reconcile against the five missing late ZIPs in order
before adopting either patch. No edits to protected archives or remote refs.
Still needed are project history and approvals, runtime packs, verified donor
inventory, authenticated Savage mapping and visual review.
