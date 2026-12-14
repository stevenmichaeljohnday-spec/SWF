#!/usr/bin/env bash
# Capture RAM from the user-supplied Basic Fun Superstars ROM with a MAME instance.
# This script does not download or distribute any ROM and never edits any master.
set -euo pipefail
if [[ $# -ne 4 ]]; then
 echo 'usage: cp455_run_mame_capture.sh /path/to/mame /path/to/wwfsstaru7.zip /new/output/dir frame_count' >&2
 exit 2
fi
MAME=$(realpath "$1"); ROM=$(realpath "$2"); OUT=$3; FRAMES=$4
[[ -f "$MAME" && -x "$MAME" && -f "$ROM" ]] || { echo 'MAME executable or owned ROM absent' >&2; exit 2; }
[[ "$FRAMES" =~ ^[1-9][0-9]*$ ]] && ((FRAMES<=3600)) || { echo 'invalid frame count' >&2; exit 2; }
[[ "$OUT" = /* && ! -e "$OUT" ]] || { echo 'output must be a new absolute directory' >&2; exit 2; }
SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
# The exact Basic Fun user-supplied archive recovered in CP453, not the MAME parent set.
EXPECTED=93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6
ACTUAL=$(sha256sum "$ROM" | cut -d' ' -f1)
[[ "$ACTUAL" == "$EXPECTED" ]] || { echo "incorrect ROM source variant SHA256: $ACTUAL" >&2; exit 2; }
ROOT=$(mktemp -d -t swf455_rom_XXXXXX)
trap 'rm -rf "$ROOT"' EXIT
ln -s "$ROM" "$ROOT/wwfsstaru7.zip"
mkdir -m 700 "$OUT"
printf '%s\n' "$EXPECTED" > "$OUT/expected_rom_sha256.txt"
# The game's inputs must be played by an actual person or previously recorded .inp.
# Driver ROM verification warnings are NOT suppressed. MAME may require matching
# parent BIOS/ROMs or a compatible build to boot this specific Basic Fun variant.
export SWF_CAPTURE_DIR="$OUT" SWF_CAPTURE_FRAMES="$FRAMES"
export SWF_CAPTURE_SKIP_FRAMES="${SWF_CAPTURE_SKIP_FRAMES:-0}"
"$MAME" wwfsstaru7 -rompath "$ROOT" -autoboot_script "$SCRIPT_DIR/cp455_mame_capture.lua" -skip_gameinfo -window
