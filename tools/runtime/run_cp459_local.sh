#!/usr/bin/env bash
# CP459 local-only verification: no source assets or masters changed.
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)
SOURCE="$ROOT/tools/multisource"
: "${CLANG:=clang}"
command -v "$CLANG" >/dev/null || { echo "Clang unavailable" >&2; exit 2; }
for required in cp448_move_events.c cp448_move_events.h cp459_verified_move_router.c cp459_verified_move_router.h test_cp459_verified_move_router.c; do
 [[ -f "$SOURCE/$required" ]] || { echo "Missing $required" >&2; exit 2; }
done
WORK=$(mktemp -d -t swf_cp459_XXXXXX)
trap 'rm -rf "$WORK"' EXIT
COMMON=(-std=c11 -Wall -Wextra -Werror -pedantic -I "$SOURCE")
SOURCES=("$SOURCE/cp448_move_events.c" "$SOURCE/cp459_verified_move_router.c" "$SOURCE/test_cp459_verified_move_router.c")
"$CLANG" "${COMMON[@]}" -O2 "${SOURCES[@]}" -o "$WORK/optimised"
"$WORK/optimised"
"$CLANG" "${COMMON[@]}" -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer "${SOURCES[@]}" -o "$WORK/sanitised"
"$WORK/sanitised"
"$CLANG" -std=c11 -O2 -S -emit-llvm -I "$SOURCE" "$SOURCE/cp459_verified_move_router.c" -o "$WORK/router.ll"
grep -q 'define' "$WORK/router.ll"
echo 'CP459 Clang, sanitizers and LLVM IR PASS'
