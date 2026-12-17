#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")" && pwd)
ASEPRITE_BIN=$(realpath "$ASEPRITE_BIN")
MASTER=$(realpath "$MASTER")
mkdir -p "$OUT"
OUT=$(realpath "$OUT")
test -x "$ASEPRITE_BIN"
test -f "$MASTER"
test -z "$(ls -A "$OUT")" || { echo 'Use empty export directory' >&2; exit 2; }
BEFORE=$(sha256sum "$MASTER")
"$ASEPRITE_BIN" -b --version
"$ASEPRITE_BIN" -b --script-param "input=$MASTER" --script-param "out=$OUT" --script "$ROOT/verify_pipeline.lua" | tee "$OUT/aseprite.log"
grep -q SWF_ASEPRITE_EDITABLE_TIMELINE_COMPLETE "$OUT/aseprite.log"
python3 "$ROOT/verify_pipeline.py" "$MASTER" "$OUT"
test "$BEFORE" = "$(sha256sum "$MASTER")"
echo 'PASS original master file unchanged'
