# CP382 — Create-A-Pro isolated candidate-import gate

Protected baseline: CP380 accepted Arcade; no game integration in this changeset.

## Independent identities
`import_gate.h` checks that a new wrestler:
- uses a non-stock slot that isn't already occupied;
- has `clone_of = CAP_UNKNOWN_SLOT`, never a clone alias;
- carries donor provenance, at least one sprite reference and an exactly 64-byte generic/input move map.

A gameplay-release check additionally requires idle, walk, run, grapple, reaction, paired victim, mirrored, contact, native render, collision, **and visual sign-off**. Setting these flags is not proof: project verification still needs actual rendered frames and paired behavior testing.

## Clang/LLVM evidence
Clang 17, `-std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer`: **PASS 13 assertions**, including rejection cases and a valid fixture. Native CP380 engine 1200-frame digest rechecked: `74c7ed06cbd31352`.

## Donor archive
Eight Basic Fun graphics candidate files passed local ZIP manifest SHA256/CRC32 checks. Their contents do not equal published MAME original ROMs, and character sprites have **not** been decoded or signed off.

## Measurements
Computed 12 stock normal-facing pose 0 and 1 tile-composition rectangles from verified CP380 pose records and native 16-pixel chain rule; **these include transparency**, so are not visual silhouette sizes. Neither documented 1990 billing measurements nor player hitboxes are inferred from them.

## Legacy clones
The archived mod inventory includes eight clone-tagged configuration files across multiple duplicated/backup mod directories. They are not eight playable wrestlers. These are excluded from Create-A-Pro independent imports.

The full source-audit reports and tools are available in the local CP382 checkpoint ZIP.
