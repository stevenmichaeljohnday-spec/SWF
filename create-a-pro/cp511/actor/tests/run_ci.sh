#!/bin/sh
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
NATIVE=${1:?Usage: run_ci.sh /path/to/staged/native}
clang -std=c11 -Wall -Wextra -Werror -O2 -I"$NATIVE/src" -I"$ROOT/src" -c "$ROOT/src/swf_factory_actor.c" -o /tmp/swf_factory_actor.o
clang -std=c11 -Wall -Wextra -Werror -O2 -I"$NATIVE/src" -I"$ROOT/src" "$ROOT/tests/test_actor.c" "$ROOT/src/swf_factory_actor.c" "$NATIVE/src/swf_factory_rgba.c" -lpng -o /tmp/swf_factory_actor_test
/tmp/swf_factory_actor_test
clang -std=c11 -Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -I"$NATIVE/src" -I"$ROOT/src" "$ROOT/tests/test_actor.c" "$ROOT/src/swf_factory_actor.c" "$NATIVE/src/swf_factory_rgba.c" -lpng -o /tmp/swf_factory_actor_sanitized
/tmp/swf_factory_actor_sanitized
clang -std=c11 -O2 -S -emit-llvm -I"$NATIVE/src" -I"$ROOT/src" "$ROOT/src/swf_factory_actor.c" -o /tmp/swf_factory_actor.ll
grep -q '@swf_factory_actor_compose' /tmp/swf_factory_actor.ll
printf 'PASS Clang, ASan/UBSan, LLVM IR actor observer\n'
clang -std=c11 -O2 -Wall -Wextra -Werror -I"$ROOT/src" "$ROOT/src/swf_factory_moveset.c" "$ROOT/tests/test_moveset.c" -o /tmp/swf_factory_moveset_local
/tmp/swf_factory_moveset_local
