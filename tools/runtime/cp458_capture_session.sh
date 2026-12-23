#!/usr/bin/env bash
# CP458: private MAME gameplay capture and strict CP457 audit.
# This script never edits Golden Master, CP380, Royal Rumble or ROMs.
set -euo pipefail
if [[ $# != 4 ]]; then
  echo 'usage: cp458_capture_session.sh /path/to/mame.sh /private/wwfsstaru7.zip /new/absolute/capture 180' >&2
  exit 2
fi
MAME=$1; ROM=$2; CAPTURE=$3; FRAMES=$4
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
[[ -f "$MAME" && -x "$MAME" ]] || { echo 'MAME launcher absent or not executable' >&2; exit 2; }
[[ -f "$ROM" && ! -L "$ROM" ]] || { echo 'Private ROM missing or symlinked' >&2; exit 2; }
[[ "$CAPTURE" == /* && ! -e "$CAPTURE" ]] || { echo 'Output must be a new absolute path' >&2; exit 2; }
[[ "$FRAMES" =~ ^[1-9][0-9]*$ ]] && (( 10#$FRAMES <= 3600 )) || { echo 'Frame count must be 1..3600' >&2; exit 2; }
EXPECTED=93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6
read -r ACTUAL _ < <(sha256sum -- "$ROM")
[[ "$ACTUAL" == "$EXPECTED" ]] || { echo "Wrong ROM SHA256: $ACTUAL" >&2; exit 3; }
"$MAME" -listfull wwfsstaru7 | grep -q 'wwfsstaru7' || { echo 'MAME driver unavailable' >&2; exit 3; }
bash "$ROOT/../multisource/cp455_run_mame_capture.sh" "$MAME" "$ROM" "$CAPTURE" "$FRAMES"
python3 "$ROOT/../runtime/cp457_capture_certifier.py" --capture "$CAPTURE" --rom "$ROM" --expected-frames "$FRAMES" --out "${CAPTURE}_source_integrity.json"
echo 'Captured and audited source bytes; visual pose/identity certification remains pending.'
