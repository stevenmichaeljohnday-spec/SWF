#!/bin/sh
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
RG="$(cd "$ROOT/../rgba/src" && pwd)"
clang -std=c11 -O2 -Wall -Wextra -Werror -I"$ROOT/tests" -I"$ROOT/src" -I"$RG" "$ROOT/src/swf_factory_actor.c" "$ROOT/tests/test_actor.c" "$RG/swf_factory_rgba.c" -lpng -o /tmp/swf511_actor_ci
/tmp/swf511_actor_ci
clang -std=c11 -O2 -Wall -Wextra -Werror -I"$ROOT/src" "$ROOT/src/swf_factory_moveset.c" "$ROOT/tests/test_moveset.c" -o /tmp/swf511_moveset_ci
/tmp/swf511_moveset_ci
clang -std=c11 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -I"$ROOT/tests" -I"$ROOT/src" -I"$RG" "$ROOT/src/swf_factory_actor.c" "$ROOT/tests/test_actor.c" "$RG/swf_factory_rgba.c" -lpng -o /tmp/swf511_actor_ci_sanitized
/tmp/swf511_actor_ci_sanitized
clang -std=c11 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -I"$ROOT/src" "$ROOT/src/swf_factory_moveset.c" "$ROOT/tests/test_moveset.c" -o /tmp/swf511_moveset_ci_sanitized
/tmp/swf511_moveset_ci_sanitized
clang -std=c11 -O2 -S -emit-llvm -I"$ROOT/tests" -I"$ROOT/src" -I"$RG" "$ROOT/src/swf_factory_actor.c" -o /tmp/swf511_actor_ci.ll
clang -std=c11 -O2 -S -emit-llvm -I"$ROOT/src" "$ROOT/src/swf_factory_moveset.c" -o /tmp/swf511_moveset_ci.ll
grep -q '@swf_factory_actor_compose' /tmp/swf511_actor_ci.ll
grep -q '@swfm_finisher' /tmp/swf511_moveset_ci.ll
printf 'PASS Clang/LLVM, ASan/UBSan, actor observer and approved moveset routing (fixture)\n'
