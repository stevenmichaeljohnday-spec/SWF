#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="${TMPDIR:-/tmp}/swf501-verify"
mkdir -p "$BUILD"
SRC="$ROOT/source/verify_overlay_catalogue.c"
clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic "$SRC" -o "$BUILD/verify"
clang -std=c11 -O2 -S -emit-llvm "$SRC" -o "$BUILD/verify.ll"
python3 "$ROOT/source/test_cp501.py" "$BUILD/verify"
clang -std=c11 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic "$SRC" -o "$BUILD/verify_san"
ASAN_OPTIONS=detect_leaks=1 "$BUILD/verify_san" "$ROOT/outputs/pairs_native.tsv"
python3 -m py_compile "$ROOT/source/recover_overlay_sequences.py" "$ROOT/source/test_cp501.py"
