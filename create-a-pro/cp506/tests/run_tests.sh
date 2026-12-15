#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CP505="${CP505_SOURCE_DIR:-$ROOT/../CP505/src}"
BANK="${SWF505_ASSET_BANK:?Specify original private SWF505 bank path}"
BUILD="${SWF506_BUILD_DIR:-$ROOT/build}"
mkdir -p "$BUILD"
FLAGS=(-std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic)
clang "${FLAGS[@]}" -fPIC -shared -DSWF505_NO_MAIN -I"$CP505" -I"$ROOT/src" "$CP505/swf505_bank.c" "$ROOT/src/swf506_named_library.c" -lz -o "$BUILD/libswf506.so"
clang "${FLAGS[@]}" -I"$CP505" -I"$ROOT/src" "$ROOT/tests/test_cp506.c" -L"$BUILD" -lswf506 -lz -Wl,-rpath,"$BUILD" -o "$BUILD/test_cp506"
clang "${FLAGS[@]}" -emit-llvm -S -I"$CP505" -I"$ROOT/src" "$ROOT/src/swf506_named_library.c" -o "$BUILD/swf506_named_library.ll"
"$BUILD/test_cp506" "$BANK" "$ROOT/assets/source_name_index.tsv"
python "$ROOT/src/export_sheets.py" --library "$BUILD/libswf506.so" --bank "$BANK" --index "$ROOT/assets/source_name_index.tsv" --manifest "$ROOT/assets/source_name_index.json" --mode one-per-actor --output "$BUILD/preview_sheets"
