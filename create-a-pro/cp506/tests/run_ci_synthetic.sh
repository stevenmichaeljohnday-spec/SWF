#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CP505="${CP505_SOURCE_DIR:-$ROOT/../../cp505/src}"
# GitHub checkout: create-a-pro/cp506 and create-a-pro/cp505 are siblings
if [[ ! -f "$CP505/swf505_bank.c" ]]; then CP505="$ROOT/../cp505/src"; fi
OUT="${SWF506_BUILD_DIR:-$ROOT/build_ci}"
mkdir -p "$OUT"
FLAGS=(-std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic)
clang "${FLAGS[@]}" "$CP505/swf505_bank.c" -lz -o "$OUT/swf505_native"
python3 "$ROOT/../cp505/tests/test_synthetic_bank.py" "$OUT/swf505_native" "$OUT/synthetic"
clang "${FLAGS[@]}" -DSWF505_NO_MAIN -I"$CP505" -I"$ROOT/src" "$ROOT/tests/test_synthetic.c" "$ROOT/src/swf506_named_library.c" "$CP505/swf505_bank.c" -lz -o "$OUT/swf506_test"
printf 'SWF506I1\t1\nsynthetic\tExample\t0\t100\t101\t2\t2\n' > "$OUT/synthetic/index.tsv"
"$OUT/swf506_test" "$OUT/synthetic/synthetic.swf505" "$OUT/synthetic/index.tsv"
python3 "$ROOT/tests/test_index_mutations.py" "$OUT/swf506_test" "$OUT/synthetic/synthetic.swf505" "$OUT/mutations"
clang "${FLAGS[@]}" -DSWF505_NO_MAIN -S -emit-llvm -I"$CP505" -I"$ROOT/src" "$ROOT/src/swf506_named_library.c" -o "$OUT/swf506_named_library.ll"
clang -std=c11 -O1 -g -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -DSWF505_NO_MAIN -I"$CP505" -I"$ROOT/src" "$ROOT/tests/test_synthetic.c" "$ROOT/src/swf506_named_library.c" "$CP505/swf505_bank.c" -lz -o "$OUT/swf506_sanitized"
ASAN_OPTIONS=detect_leaks=1 "$OUT/swf506_sanitized" "$OUT/synthetic/synthetic.swf505" "$OUT/synthetic/index.tsv"
clang -std=c11 -O0 -g -fno-inline -fno-pie -no-pie -DSWF505_NO_MAIN -I"$CP505" -I"$ROOT/src" "$ROOT/tests/test_synthetic.c" "$ROOT/src/swf506_named_library.c" "$CP505/swf505_bank.c" -lz -o "$OUT/swf506_debug_elf"
