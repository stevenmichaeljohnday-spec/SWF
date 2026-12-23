#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
clang -std=c11 -Wall -Wextra -Werror -O2 -fPIC -shared src/swf507_geometry.c -o build/libswf507_geometry.so
clang -std=c11 -Wall -Wextra -Werror -g -O0 src/swf507_geometry.c tests/test_native.c -o build/swf507_debug_elf
clang -std=c11 -Wall -Wextra -Werror -S -emit-llvm src/swf507_geometry.c -o build/swf507_geometry.ll
clang -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer src/swf507_geometry.c tests/test_native.c -o build/swf507_sanitized
./build/swf507_debug_elf
./build/swf507_sanitized
printf 'SWF507_LLVM_IR_PASS\n'
