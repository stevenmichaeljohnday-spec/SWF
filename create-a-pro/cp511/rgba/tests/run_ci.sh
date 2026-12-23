#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
# Both files must compile strictly, and synthetic high-colour PNGs must pass.
python3 "$ROOT/../factory/tests/test_native_audit.py"
clang -std=c11 -O2 -Wall -Wextra -Werror -I"$ROOT/src" "$ROOT/src/swf_factory_rgba.c" "$ROOT/tests/test_rgba.c" -lpng -o /tmp/swf-rgba-test
/tmp/swf-rgba-test
clang -std=c11 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -I"$ROOT/src" "$ROOT/src/swf_factory_rgba.c" "$ROOT/tests/test_rgba.c" -lpng -o /tmp/swf-rgba-sanitized
/tmp/swf-rgba-sanitized
clang -std=c11 -O2 -Wall -Wextra -Werror -I"$ROOT/src" -S -emit-llvm "$ROOT/src/swf_factory_rgba.c" -o /tmp/swf_factory_rgba.ll
clang -std=c11 -O2 -Wall -Wextra -Werror -I"$ROOT/src" -S -emit-llvm "$ROOT/../factory/src/swf_factory_audit.c" -o /tmp/swf_factory_audit_rgba.ll
grep -q '@swf_factory_rgba_blit' /tmp/swf_factory_rgba.ll
grep -q '@swf_factory_rgba_preview' /tmp/swf_factory_rgba.ll
printf 'PASS LLVM IR, full-colour native compositor, sanitizer and fixtures\n'
