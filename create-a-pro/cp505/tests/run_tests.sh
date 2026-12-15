#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
mkdir -p /tmp/swf505_tests
clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic "$ROOT/src/swf505_bank.c" -lz -o /tmp/swf505_tests/native
clang -std=c11 -O2 -DSWF505_NO_MAIN -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic -I "$ROOT/src" "$ROOT/tests/test_import_api.c" "$ROOT/src/swf505_bank.c" -lz -o /tmp/swf505_tests/import
clang -std=c11 -O2 -DSWF505_NO_MAIN -S -emit-llvm "$ROOT/src/swf505_bank.c" -o /tmp/swf505_tests/native.ll
python3 "$ROOT/tests/test_synthetic_bank.py" /tmp/swf505_tests/native /tmp/swf505_tests/synthetic
/tmp/swf505_tests/import /tmp/swf505_tests/synthetic/synthetic.swf505 1 4
clang -std=c11 -O1 -g -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer "$ROOT/src/swf505_bank.c" -lz -o /tmp/swf505_tests/sanitized
ASAN_OPTIONS=detect_leaks=1 /tmp/swf505_tests/sanitized /tmp/swf505_tests/synthetic/synthetic.swf505 --verify
if [ -f "$ROOT/outputs/swf505_recovered_animation_bank.swf505" ]; then
  /tmp/swf505_tests/native "$ROOT/outputs/swf505_recovered_animation_bank.swf505" --verify
  /tmp/swf505_tests/import "$ROOT/outputs/swf505_recovered_animation_bank.swf505" 846 11541
  python3 "$ROOT/tests/verify_original_frame_bank.py" "$ROOT/outputs/swf505_recovered_animation_bank.swf505" "$ROOT/inputs/CP503_source_pixel_frame_evidence.csv" "$ROOT/outputs/swf505_source_clip_manifest.json"
  ASAN_OPTIONS=detect_leaks=1 /tmp/swf505_tests/sanitized "$ROOT/outputs/swf505_recovered_animation_bank.swf505" --verify
fi
printf 'SWF505_REUSABLE_NATIVE_ORIGINAL_PIXEL_ASSETS_PASS\n'
