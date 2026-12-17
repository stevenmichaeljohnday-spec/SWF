#!/usr/bin/env bash
# CP519 Bulldog: the approved in-game repair 2 is the only production input.
# Usage: verify_approved_aseprite.sh ASEPRITE_BIN MASTER_PNG EMPTY_OUT_DIR
set -euo pipefail
[[ $# == 3 ]] || { echo 'usage: verify_approved_aseprite.sh ASEPRITE_BIN MASTER_PNG EMPTY_OUT_DIR' >&2; exit 2; }
ROOT=$(cd "$(dirname "$0")" && pwd)
export ASEPRITE_BIN=$(realpath "$1")
export MASTER=$(realpath "$2")
export OUT="$3"
EXPECTED=636d3b9ce83538cc8ffcace37d46f5b83ab1fb35e6752066723b7d7d61f563ef
ACTUAL=$(sha256sum "$MASTER" | cut -d' ' -f1)
[[ "$ACTUAL" == "$EXPECTED" ]] || { echo 'REJECT: not the approved Bulldog in-game Repair 2 artwork' >&2; exit 3; }
printf 'Approved Bulldog in-game master SHA256 %s\n' "$ACTUAL"
exec bash "$ROOT/verify_pipeline.sh"
