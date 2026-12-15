#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic "$root/source/verify_pixel_evidence.c" -o /tmp/swf_cp503_verify
clang -std=c11 -O2 -S -emit-llvm "$root/source/verify_pixel_evidence.c" -o /tmp/swf_cp503_verify.ll
/tmp/swf_cp503_verify "$root/outputs/pixel_validation_native.tsv"
python3 "$root/source/verify_export_consistency.py" "$root/outputs"
python3 "$root/source/test_native_validator.py" /tmp/swf_cp503_verify "$root/outputs/pixel_validation_native.tsv"
clang -std=c11 -O1 -g -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer "$root/source/verify_pixel_evidence.c" -o /tmp/swf_cp503_verify_san
ASAN_OPTIONS=detect_leaks=1 /tmp/swf_cp503_verify_san "$root/outputs/pixel_validation_native.tsv"
if [[ -n "${CP482_SOURCE:-}" ]]; then
  test -f "$CP482_SOURCE/evidence/retro_texture_atlas_bank.csv"
  test -x "$CP482_SOURCE/evidence/swf482_decode"
  mkdir -p /tmp/swf_cp503_regenerated
  python3 "$root/source/audit_role_pixels.py" \
    --frames "$root/inputs/candidate_source_frame_geometry.csv" \
    --candidates "$root/inputs/role_counterpart_candidates.csv" \
    --atlases "$CP482_SOURCE/evidence/retro_texture_atlas_bank.csv" \
    --donor "$CP482_SOURCE/private" \
    --decoder "$CP482_SOURCE/evidence/swf482_decode" \
    --out /tmp/swf_cp503_regenerated
  cmp "$root/outputs/source_pixel_frame_evidence.csv" /tmp/swf_cp503_regenerated/source_pixel_frame_evidence.csv
  cmp "$root/outputs/source_pixel_candidate_summary.csv" /tmp/swf_cp503_regenerated/source_pixel_candidate_summary.csv
  cmp "$root/outputs/pixel_validation_native.tsv" /tmp/swf_cp503_regenerated/pixel_validation_native.tsv
  echo 'SWF_CP503_REEXTRACTION_SOURCE_RGB_PASS'
else
  echo 'CP503 no CP482_SOURCE supplied: donor YYTEX regeneration skipped (public CI still validates exported catalogue)'
fi
echo 'SWF_CP503_DONOR_PIXEL_AUDIT_LOCAL_PASS'
