#!/usr/bin/env bash
# CP453 offline Ghidra check; never download unverified executables.
set -euo pipefail
SOURCE=${1:-"$PWD/wwe17"}
if [[ ! -f "$SOURCE" ]]; then echo "Recovered application absent: $SOURCE" >&2; exit 2; fi
if [[ -n "${GHIDRA_HOME:-}" && -x "${GHIDRA_HOME}/support/analyzeHeadless" ]]; then
  GHIDRA_BIN="${GHIDRA_HOME}/support/analyzeHeadless"
elif command -v analyzeHeadless >/dev/null 2>&1; then
  GHIDRA_BIN="$(command -v analyzeHeadless)"
else
  echo "Ghidra headless not installed or connected. Official verified package: ghidra_12.2_PUBLIC_20261016.zip (NSA GitHub release); no network download in this runtime." >&2
  exit 3
fi
WORK="${SWF_GHIDRA_WORKDIR:-/tmp/swf_cp453_ghidra}"; mkdir -p "$WORK"
"$GHIDRA_BIN" "$WORK" SWF_CP453 -import "$SOURCE" -analysisTimeoutPerFile 300 \
 -scriptPath "$(cd "$(dirname "$0")" && pwd)" -postScript SWF_CP453_BasicFunAudit.java
