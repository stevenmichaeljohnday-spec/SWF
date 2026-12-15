#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic -c src/swf509_authored_rate.c -o build/swf509_rate.o
clang -std=c11 -O0 -g -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic src/swf509_authored_rate.c tests/test_native.c -lm -o build/swf509_debug_elf
clang -std=c11 -O2 -emit-llvm -S src/swf509_authored_rate.c -o build/swf509_authored_rate.ll
clang -std=c11 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer src/swf509_authored_rate.c tests/test_native.c -lm -o build/swf509_san
./build/swf509_debug_elf
ASAN_OPTIONS=detect_leaks=1 ./build/swf509_san
if command -v llvm-objdump >/dev/null 2>&1; then
  llvm-objdump --syms build/swf509_debug_elf | grep swf509_sample_default
elif command -v nm >/dev/null 2>&1; then
  nm build/swf509_debug_elf | grep swf509_sample_default
else
  echo 'No ELF symbol inspector available' >&2; exit 1
fi
printf 'SWF509_CLANG_LLVM_SANITIZER_PASS\n'
