#!/usr/bin/env bash
set -euo pipefail
# Requires official Aseprite-v1.3.18.7-Source.zip and matching Skia-Linux-Release-x64.zip.
ROOT=$(cd "$(dirname "$0")" && pwd)
SOURCE_ZIP=${SOURCE_ZIP:-/mnt/data/Aseprite-v1.3.18.7-Source.zip}
SKIA_ZIP=${SKIA_ZIP:-/mnt/data/Skia-Linux-Release-x64.zip}
WORK=${ASEPRITE_BUILD_ROOT:-"$ROOT/working"}
for f in "$SOURCE_ZIP" "$SKIA_ZIP"; do test -f "$f" || { echo "Missing $f" >&2; exit 2; }; done
command -v clang && command -v clang++ && command -v cmake && command -v ninja
mkdir -p "$WORK/source" "$WORK/skia"
python3 - "$SOURCE_ZIP" "$SKIA_ZIP" "$WORK" <<'PY'
from pathlib import Path
import zipfile,sys
for p,d in [(Path(sys.argv[1]),Path(sys.argv[3])/'source'),(Path(sys.argv[2]),Path(sys.argv[3])/'skia')]:
 with zipfile.ZipFile(p) as z:
  assert z.testzip() is None, f'Archive corrupt {p}'
  z.extractall(d)
print('Source and Skia extracted')
PY
export CC=clang CXX=clang++
cmake -S "$WORK/source" -B "$WORK/build" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_CXX_FLAGS:STRING=-stdlib=libstdc++ \
  -DCMAKE_EXE_LINKER_FLAGS:STRING=-stdlib=libstdc++ \
  -DLAF_BACKEND=skia \
  -DSKIA_DIR="$WORK/skia" \
  -DSKIA_LIBRARY_DIR="$WORK/skia/out/Release-x64" \
  -DSKIA_LIBRARY="$WORK/skia/out/Release-x64/libskia.a" \
  -DENABLE_SCRIPTING=ON -DENABLE_NEWS=OFF -DENABLE_UPDATER=OFF \
  -DENABLE_WEBSOCKET=OFF -DENABLE_CCACHE=OFF
ninja -C "$WORK/build" -j 2 aseprite
"$WORK/build/bin/aseprite" -b --version
