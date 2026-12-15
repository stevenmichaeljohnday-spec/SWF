#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/../../.."
mkdir -p /tmp/swf-cp511
clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic \
  -Icreate-a-pro/cp511/src create-a-pro/cp511/src/swf511_registry.c \
  create-a-pro/cp511/tests/test_registry.c -lm -o /tmp/swf-cp511/registry-test
if [[ $# -eq 0 ]]; then /tmp/swf-cp511/registry-test; else /tmp/swf-cp511/registry-test "$1"; fi
clang -std=c11 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer \
  -Icreate-a-pro/cp511/src create-a-pro/cp511/src/swf511_registry.c \
  create-a-pro/cp511/tests/test_registry.c -lm -o /tmp/swf-cp511/registry-sanitized
if [[ $# -eq 0 ]]; then /tmp/swf-cp511/registry-sanitized; else /tmp/swf-cp511/registry-sanitized "$1"; fi
clang -std=c11 -O2 -S -emit-llvm create-a-pro/cp511/src/swf511_registry.c \
  -Icreate-a-pro/cp511/src -o /tmp/swf-cp511/swf511_registry.ll
clang -std=c11 -O0 -g -fno-inline -fno-pie -no-pie \
  -Icreate-a-pro/cp511/src create-a-pro/cp511/src/swf511_registry.c \
  create-a-pro/cp511/tests/test_registry.c -lm -o /tmp/swf-cp511/registry-symbols

clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic \
  -Icreate-a-pro/cp511/src -Icreate-a-pro/retromania/native/fixtures_cp496 \
  create-a-pro/cp511/src/swf511_registry.c create-a-pro/cp511/tests/test_engine_abi.c \
  -lm -o /tmp/swf-cp511/engine-abi-projection-test
/tmp/swf-cp511/engine-abi-projection-test
