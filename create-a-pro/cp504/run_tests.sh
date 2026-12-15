#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
TMP="$(mktemp -d)"; trap 'rm -rf "$TMP"' EXIT
python3 "$ROOT/source/test_cp504.py"
CAND="$ROOT/inputs/role_counterpart_candidates.csv"
FRAMES="$ROOT/inputs/source_pixel_frame_evidence.csv.gz"
REPORT="$ROOT/inputs/audit_report.json"
[ -f "$CAND" ] || CAND="$ROOT/../cp502/outputs/role_counterpart_candidates.csv"
[ -f "$FRAMES" ] || FRAMES="$ROOT/../cp503/outputs/source_pixel_frame_evidence.csv.gz"
[ -f "$REPORT" ] || REPORT="$ROOT/../cp503/outputs/audit_report.json"
python3 "$ROOT/source/build_motion_qa.py" \
 --candidates "$CAND" \
 --frames "$FRAMES" \
 --cp503-report "$REPORT" --out "$TMP"
for f in candidate_motion_qa.csv motion_qa_native.tsv report.json;do cmp "$ROOT/outputs/$f" "$TMP/$f";done
if [ -f "$ROOT/outputs/source_ordinal_geometry.csv" ]; then
  cmp "$ROOT/outputs/source_ordinal_geometry.csv" "$TMP/source_ordinal_geometry.csv"
else
  python3 - "$ROOT/outputs/source_ordinal_geometry.csv.gz" "$TMP/source_ordinal_geometry.csv" <<'PYTEST'
import gzip,sys
with gzip.open(sys.argv[1],'rb') as actual, open(sys.argv[2],'rb') as expected:
    assert actual.read()==expected.read()
print('SWF_CP504_SOURCE_ORDINAL_GEOMETRY_MATCH_PASS')
PYTEST
fi
flags=(-std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic)
clang "${flags[@]}" "$ROOT/source/verify_motion_qa.c" -o "$TMP/verify"
mkdir -p "$ROOT/evidence"
clang -std=c11 -O2 -S -emit-llvm "$ROOT/source/verify_motion_qa.c" -o "$ROOT/evidence/verify_motion_qa.ll"
"$TMP/verify" "$ROOT/outputs/motion_qa_native.tsv"
python3 "$ROOT/source/test_native_mutations.py" "$TMP/verify" "$ROOT/outputs/motion_qa_native.tsv"
clang "${flags[@]}" -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer "$ROOT/source/verify_motion_qa.c" -o "$TMP/verify_san"
ASAN_OPTIONS=detect_leaks=1 "$TMP/verify_san" "$ROOT/outputs/motion_qa_native.tsv"
echo SWF_CP504_SOURCE_MOTION_QA_LOCAL_PASS
