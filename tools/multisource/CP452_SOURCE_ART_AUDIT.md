# CP452 original Superstars artwork vs CP451 Treatment D palette (14 Dec 2026)

Inputs are the **original authenticated 1989 standing source PNGs**, not CP447's later approved A reference canvases. Match each original PNG SHA-256 against CP442's source audit before admitting it.

| Actor | Original file | CP442 PNG SHA-256 | Out-of-palette colours | Result |
|---|---|---|---:|---|
| André the Giant | `andre_original_49x102.png` | `6ed803ae97ef88e0f04dd0acd19165f712cb74f3c193af832c5fe5f68a4b431d` | 0 | 49x102 → 56x118 uniform scale, C11 Treatment D **palette only** accepted; new preview is not approved artwork. |
| Hulk Hogan | `hogan_original_44x87.png` | `3a0a7d72aab172356eab661b02ae3ab371d826487c05fffb5a97bcccb7894684` | 9 | Native converter **correctly rejects** original-source palette. Approved CP447 A->D standing reference still reproduces byte-for-byte, but does not authorize unknown original bank recolours. |

Nine opaque Hogan colours outside the current approved mapping, expressed as packed RGBA: `000000FF`, `222222FF`, `BB0000FF`, `BB9900FF`, `CC6622FF`, `EE8866FF`, `EECC55FF`, `FFBB99FF`, `FFEECCFF`.

The André original natural-source conversion differs from the separately approved CP447 standing Treatment D reference at 3,273 RGBA pixel positions, including 1,525 alpha positions. These differences reflect distinct source geometry/pose placement and missing CP447 pose-specific corrections. **Do not accept the natural-source pilot as the final approved André sprite.** It is a valid conservative stage output requiring visual review.

Hogan original is likely multi-palette source artwork; reconstruct the missing donor palette relationship from authenticated source evidence before permitting batch conversion. No invented mappings, inferred timing, new character animations, or game integration.

All outputs are generated outside original source folders. Complete 1989 actor animation sequences remain unrecovered.
