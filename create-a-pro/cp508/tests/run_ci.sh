#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
clang -std=c11 -Wall -Wextra -Werror -O2 -fPIC -shared src/swf508_geometry.c -o build/libswf508_geometry.so
clang -std=c11 -Wall -Wextra -Werror -O0 -g src/swf508_geometry.c tests/test_native.c -o build/swf508_debug_elf
clang -std=c11 -Wall -Wextra -Werror -S -emit-llvm src/swf508_geometry.c -o build/swf508_geometry.ll
clang -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer src/swf508_geometry.c tests/test_native.c -o build/swf508_sanitized
./build/swf508_debug_elf
./build/swf508_sanitized
printf 'SWF508_LLVM_IR_PASS\n'
