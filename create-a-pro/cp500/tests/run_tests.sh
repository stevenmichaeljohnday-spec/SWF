#!/usr/bin/env bash
set -euo pipefail
here="$(cd "$(dirname "$0")/.." && pwd)"
mkdir -p "$here/evidence"
if [[ -z "${SDL2_INC:-}" ]]; then
  if [[ -f /usr/include/SDL2/SDL.h ]]; then SDL2_INC=/usr/include/SDL2
  else SDL2_INC=/tmp/swf_sdl/SDL2-2.30.12/include; fi
fi
GM_HEADERS="${GM_HEADERS:-}"
GM_FLAGS=()
if [[ -n "$GM_HEADERS" ]]; then GM_FLAGS=(-DSWF500_USE_ORIGINAL_GM_HEADERS -I"$GM_HEADERS"); fi
if [[ -z "${SDL2_LIB:-}" ]]; then
  if command -v sdl2-config >/dev/null 2>&1; then SDL2_LIB=-lSDL2
  else SDL2_LIB=-l:libSDL2-2.0.so.0; fi
fi
flags=(-std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic)
clang "${flags[@]}" "$here/src/swf500_scene.c" "$here/tests/test_scene.c" -I"$here/src" -o "$here/evidence/test_scene"
"$here/evidence/test_scene"
clang "${flags[@]}" "$here/src/swf500_scene.c" "$here/src/swf500_engine_bridge.c" "$here/tests/test_engine_bridge.c" -I"$here/src" "${GM_FLAGS[@]}" -o "$here/evidence/test_bridge"
clang "${flags[@]}" "$here/src/swf500_scene.c" "$here/src/swf500_engine_bridge.c" "$here/tests/test_engine_weak.c" -I"$here/src" "${GM_FLAGS[@]}" -o "$here/evidence/test_bridge_weak"
"$here/evidence/test_bridge_weak"
"$here/evidence/test_bridge"
clang "${flags[@]}" "$here/src/swf500_scene.c" "$here/src/swf500_engine_bridge.c" "$here/tests/test_engine_weak.c" -I"$here/src" "${GM_FLAGS[@]}" -o "$here/evidence/test_bridge_weak"
"$here/evidence/test_bridge_weak"
clang "${flags[@]}" -I"$SDL2_INC" "$here/src/swf500_scene.c" "$here/src/swf500_native_host.c" "$SDL2_LIB" -o "$here/evidence/swf500_host"
clang "${flags[@]}" -S -emit-llvm "$here/src/swf500_scene.c" -o "$here/evidence/swf500_scene.ll"
clang "${flags[@]}" -S -emit-llvm "$here/src/swf500_engine_bridge.c" -I"$here/src" "${GM_FLAGS[@]}" -o "$here/evidence/swf500_engine_bridge.ll"
clang -std=c11 -O1 -g -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer "$here/src/swf500_scene.c" "$here/tests/test_scene.c" -I"$here/src" -o "$here/evidence/test_scene_san"
ASAN_OPTIONS=detect_leaks=1 "$here/evidence/test_scene_san"
python3 "$here/tests/test_ci_host.py" "$here/evidence/swf500_host"
if [[ -f "$here/scenes/registry.json" && -f "$here/../CP499/native/scenes/rm_bwoRing.native.rgba" ]]; then
  python3 "$here/tests/test_real_rooms.py" "$here/evidence/swf500_host"
else
  echo "SWF_CP500_DONOR_BASELINE_SKIPPED: restore sibling CP499 native scenes and regenerate CP500 packets"
fi
echo 'SWF_CP500_NATIVE_SYSTEM_PASS: Clang, LLVM, SDL2, ASAN, UBSAN, scenes, actors, transitions, engine boundary'
