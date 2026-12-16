#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")" && pwd)
ASEPRITE_BIN=${ASEPRITE_BIN:-"$ROOT/working/build/bin/aseprite"}
MASTER=${MASTER:-"$ROOT/approved_Bulldog_master.png"}
OUT=${OUT:-"$ROOT/exports"}
test -x "$ASEPRITE_BIN"
test -f "$MASTER"
mkdir -p "$OUT"
"$ASEPRITE_BIN" -b \
  --script-param "input=$MASTER" \
  --script-param "project=$OUT/bulldog_master.aseprite" \
  --script-param "roundtrip=$OUT/bulldog_master_roundtrip.png" \
  --script-param "sheet=$OUT/bulldog_master_atlas.png" \
  --script-param "data=$OUT/bulldog_master_atlas.json" \
  -script "$ROOT/import_export.lua"
python3 "$ROOT/check_roundtrip.py" "$MASTER" "$OUT/bulldog_master_roundtrip.png" "$OUT/bulldog_master_atlas.png" "$OUT/bulldog_master_atlas.json"
