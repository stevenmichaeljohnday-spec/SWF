# CP394 — Authentic Stock Sprite Frame Measurement Bridge

Date: 2026-12-13. Draft Create-A-Pro branch; do not merge until genuine gameplay contact and visual gates are certified.

The private CP394 archive contains authentic 1991 indexed sprite artwork and derived frame masks for stock row 04 and row 02 pose 0, reconstructing tile chains per CP380 native src/video.c. Pixel-level bounding boxes and contour-edge samples are measured on a common 320x240 stage and passed through CP393's unchanged numerical audit.

Illustrative source-art positions: row 04 occupied [60,60,114,166), 2976 foreground px; row 02 occupied [171,62,228,166), 2991 px. At scanline y=115, signed contour error -82px against tolerance 4px means the review gate remains closed. This is deliberately separated original pose artwork, not a failing live grapple.

CP392/393/394 optimized Clang 17 C11, sanitizers and LLVM IR pass locally. The original sprite binaries, PGM masks, screenshots, hash manifests and Python donor-reconstruction exporter are retained in the private Drive ZIP, not uploaded into this public repository.

The C source is independent from the protected Golden Master and accepted CP380; Royal Rumble is untouched. New code does **not** integrate live per-actor render or hitbox geometry, infer combat landmarks, unlock a new wrestler or certify animations. Native in-match paired-frame capture and visual inspection remain hard blockers.

Private checkpoint: https://drive.google.com/file/d/1VCvcpEPWZPTpvgVGDwN4459MCyP5avAr/view
Related draft PR: #37.
