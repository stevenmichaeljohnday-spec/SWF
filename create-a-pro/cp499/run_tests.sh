#!/usr/bin/env bash
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
mkdir -p "$here/build"
SDL2_INC="${SDL2_INC:-/tmp/swf_sdl/SDL2-2.30.12/include}"
SDL_LIB="${SDL_LIB:--l:libSDL2-2.0.so.0}"
COMMON=(-std=c11 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic -I"$SDL2_INC")
clang "${COMMON[@]}" -O2 "$here/swf499_sdl_renderer.c" "$SDL_LIB" -o "$here/build/swf499_renderer"
clang "${COMMON[@]}" -O2 -S -emit-llvm "$here/swf499_sdl_renderer.c" -o "$here/build/swf499_renderer.ll"
python3 "$here/test_native_scene.py" "$here/build/swf499_renderer"
if [[ -n "${CP482_SOURCE:-}" ]];then
  for room in rm_bwoRing rm_RetropaloozaRing rm_schoolRing rm_beachWrestlingFigure rm_beachStomp rm_BlitzProBeachArena rm_TMGRing rm_RetroWorldExpo; do
    python3 "$here/../render_source_scene.py" "$CP482_SOURCE" "$room"
    python3 "$here/export_scene_pack.py" "$CP482_SOURCE" "$room"
    SDL_VIDEODRIVER=dummy "$here/build/swf499_renderer" "$here/scenes/$room.swf499" "$here/scenes/$room.native.rgba" --display
  done
  python3 "$here/verify_native_matches.py"
fi
