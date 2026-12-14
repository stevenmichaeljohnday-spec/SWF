#!/usr/bin/env bash
# CP437 reproducible reference run. ROMs remain private in $SWF_ROM_DIR.
set -euo pipefail
: "${MAME_APPIMAGE:?set MAME_APPIMAGE to the executable AppImage path}"
: "${SWF_ROM_DIR:?set SWF_ROM_DIR to directory containing private wwfsstaru7.zip}"
: "${SWF_REF_OUTPUT:?set SWF_REF_OUTPUT to an empty lab output directory}"
: "${SWF_X11_KEY:?set SWF_X11_KEY to compiled x11_input executable path}"
mkdir -p "$SWF_REF_OUTPUT"
"$MAME_APPIMAGE" --appimage-extract-and-run -rompath "$SWF_ROM_DIR" \
    -video soft -sound none -window -skip_gameinfo -seconds_to_run 42 \
    -aviwrite "$SWF_REF_OUTPUT/superstars_live.avi" wwfsstaru7 \
    > "$SWF_REF_OUTPUT/mame.log" 2>&1 &
pid=$!
trap 'kill "$pid" 2>/dev/null || true' EXIT
sleep 6
"$SWF_X11_KEY" 5 180
sleep 1
"$SWF_X11_KEY" 1 180
sleep 2
"$SWF_X11_KEY" Return 180
sleep 2
"$SWF_X11_KEY" Control_L 180
sleep 14
for key in Right Up Left Down Control_L Alt_L Right Control_L; do
    "$SWF_X11_KEY" "$key" 280
    sleep 0.25
done
wait "$pid"
trap - EXIT
