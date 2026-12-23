#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
python3 "$ROOT/tests/test_native_audit.py"
clang -std=c11 -O2 -Wall -Wextra -Werror -I"$ROOT/src" -S -emit-llvm "$ROOT/src/swf_factory_audit.c" -o /tmp/swf_factory_audit.ll
grep -q 'swf_factory_audit' /tmp/swf_factory_audit.ll
printf 'PASS native factory audit: unconstrained colour, dimensions, decode, LLVM
'
