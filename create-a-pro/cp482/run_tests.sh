#!/usr/bin/env bash
set -euo pipefail
P="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
C="$P/dependencies";S="$P/source";E="$P/evidence"
mkdir -p "$E"
clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic -I"$S" -I"$C" \
  "$C/swf477_yytex.c" "$S/swf482_sprite_conversion.c" \
  "$P/tests/test_swf482_sprite_conversion.c" -lbz2 -o "$E/test_swf482"
"$E/test_swf482"
clang -std=c11 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer \
  -Wall -Wextra -Werror -pedantic -I"$S" -I"$C" \
  "$C/swf477_yytex.c" "$S/swf482_sprite_conversion.c" \
  "$P/tests/test_swf482_sprite_conversion.c" -lbz2 -o "$E/test_swf482_san"
"$E/test_swf482_san"
clang -O2 -S -emit-llvm -I"$S" -I"$C" "$S/swf482_sprite_conversion.c" -o "$E/swf482_sprite_conversion.ll"
grep -q 'define.*@swf482_reconstruct_source' "$E/swf482_sprite_conversion.ll"
clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic -I"$S" -I"$C" \
  "$C/swf479_gm_form.c" "$C/swf481_retro_map.c" "$C/swf477_yytex.c" \
  "$S/swf482_sprite_conversion.c" "$S/swf482_real_probe.c" -lbz2 -o "$E/swf482_real_probe"
clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic -I"$S" -I"$C" \
  "$C/swf477_yytex.c" "$S/swf482_yytex_decode.c" -lbz2 -o "$E/swf482_decode"
DB="$P/private/data.win"
if [ ! -f "$DB" ]; then DB="$P/../retromania_recovered/data.win"; fi
if [ -f "$DB" ] && [ -f "$P/private/ax_0.yytex" ]; then
  "$E/swf482_real_probe" "$DB" "$P/private/ax_0.yytex" \
      spr_AxIdle 0 "$E/ax_idle_native_original.rgba"
fi
python3 -m py_compile "$S"/*.py
python3 "$P/tests/test_restore_cp482.py"
printf '%s\n' 'SWF_CP482_NATIVE_BUILD_SANITIZER_LLVM_PASS'
