#!/usr/bin/env bash
# Run in a disposable native tree after applying sprite.patch and motion.patch.
set -euo pipefail
T=$(cd "$(dirname "$0")" && pwd)
export CC=${CC:-clang}
export UBSAN_OPTIONS=halt_on_error=1
tmp=$(mktemp -d)
export tmp
trap 'rm -f "$tmp"/*.o "$tmp/test"; rmdir "$tmp"' EXIT
"$CC" -std=c11 -Wall -Wextra -Werror -Isrc -fsyntax-only "$T/registry.c" "$T/lineup.c"
for f in src/*.c src/vendor/*.c tools/*.c; do
    case $f in src/video.c|src/main.c) continue;; esac
    echo "$f"
done | xargs -P4 -n1 bash -c '"$CC" -O0 -g -fsanitize=address,undefined -Isrc -c "$0" -o "$tmp/${0//\//_}.o"'
"$CC" -O0 -g -fsanitize=address,undefined -Isrc -Dmain=original_main -c src/main.c -o "$tmp/main.o"
"$CC" -O0 -g -fsanitize=address,undefined -Isrc "$T"/registry{,_test}.c "$T/lineup.c" "$tmp"/*.o \
    -Wl,--wrap=eng_ws_base -lm -l:libpng16.so.16 -l:libSDL2-2.0.so.0 -o "$tmp/test"
"$tmp/test"
