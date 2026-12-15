#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
python3 "$ROOT/tests/test_native_audit.py"
clang -std=c11 -O2 -Wall -Wextra -Werror -I"$ROOT/src" -S -emit-llvm "$ROOT/src/swf_factory_audit.c" -o /tmp/swf_factory_audit.ll
if ! grep -q 'swf_factory_audit' /tmp/swf_factory_audit.ll; then exit 1; fi
printf 'PASS LLVM IR native audit symbol\n'
