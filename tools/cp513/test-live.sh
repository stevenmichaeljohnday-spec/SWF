#!/usr/bin/env bash
# Run inside a clean copy of CP512 native. Argument: directory containing build/*.pak.
set -euo pipefail
T=$(cd "$(dirname "$0")" && pwd)
runtime=$(realpath "$1")
root=$PWD
export CC=${CC:-clang} UBSAN_OPTIONS=halt_on_error=1
test -f "$runtime/build/base.pak"
test ! -e src/actor.h
cp "$T"/independent.{inc,h} "$T/actor.h" "$T/geometry.h" src/
for change in sprite motion admission live geometry; do
    patch -p1 < "$T/$change.patch"
done
flags=(-O0 -g -fsanitize=address,undefined -Isrc)
libs=(-lm -l:libpng16.so.16 -l:libSDL2-2.0.so.0)
mkdir testobj
printf '%s\n' src/*.c tools/*.c src/vendor/*.c | xargs -P4 -n1 bash -c '
    flags=()
    if [[ $0 == src/main.c ]]; then flags+=(-Dmain=original_main); fi
    "$CC" -O0 -g -fsanitize=address,undefined -Isrc "${flags[@]}" -c "$0" -o "testobj/${0//\//_}.o"'
"$CC" "${flags[@]}" -std=c11 -Wall -Wextra -Werror -fsyntax-only "$T"/{registry,lineup,live,live_test}.c
echo 'extern int original_main(int,char **); int main(int n,char **v){return original_main(n,v);}' > stock_main.c
"$CC" "${flags[@]}" stock_main.c testobj/*.o "${libs[@]}" -o stock
(cd "$runtime"; "$root/stock" --selftest --frames 1200) > stock.txt
diff baseline.txt stock.txt
cat stock.txt
# Instrument the definition itself to catch even package-local calls.
sed '/^int eng_ws_base(int id)$/,+1{ /^{$/a\    fprintf(stderr,"forbidden base lookup %d\\n",id); abort();
}' src/package.c > strict.c
grep -q 'forbidden base lookup' strict.c
"$CC" "${flags[@]}" -c strict.c -o testobj/src_package.c.o
"$CC" "${flags[@]}" "$T"/{registry,lineup,live,live_test}.c testobj/*.o "${libs[@]}" -o live
mkdir -p isolated/build
ln -s "$runtime/build/base.pak" "$runtime/build/gfx.pak" isolated/build/
cd isolated
export WF_NOPKG=1
"$root/live"
"$root/live" reverse
"$root/live" reverse slow
