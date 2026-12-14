#!/usr/bin/env bash
set -euo pipefail
bin="$1"
if "$bin" Return 0 > /dev/null 2>&1; then echo 'accepted zero hold time' >&2;exit 1; fi
if "$bin" DefinitelyInvalidKey 50 > /dev/null 2>&1; then echo 'accepted invalid keysym' >&2;exit 1; fi
xvfb-run -a "$bin" Return 120 | grep -F 'key Return hold 120ms emitted'
printf 'CP437_X11_INPUT_SMOKE_PASS\n'
