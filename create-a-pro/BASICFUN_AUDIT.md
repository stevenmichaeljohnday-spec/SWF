# CP381 — Basic Fun firmware audit

Analyzed the user-supplied Basic Fun WWE Ultra 17 Allwinner `IMAGEWTY` firmware image using a local ZIP-record scanner with per-entry decompression, size, and CRC verification.

- 57 validated embedded local-file records, including 15 `wwfwfest/` members.
- Identified 8 `WWF Superstars` graphics-region ROM-named entries, including six sprites and two background-ROM candidates: `c951.114`, `24j4-0.115`, `24j5-0.116`, `c950.117`, `24j2-0.118`, `24j3-0.119`, `24j6-0.112`, `24j7-0.113`.
- Another embedded ROM family is `Super Dodge Ball`, not a wrestling graphics source.

**Important discrepancy:** Embedded Superstars entries have internal validated ZIP checksums, but their data CRC32 values differ from published MAME WWF Superstars ROM checksums. The embedded WrestleFest bytes likewise differ from CP380 ROM files. They should be treated as firmware-derived donor candidates, **not** identical original MAME ROM dumps or already verified arcade sprites.

No accepted gameplay or Golden Master data changed. See local `CP381_BasicFun_Superstars_Graphics_Donor.zip` and `CP381_Create_A_Pro_Development.zip` for recovered source entries, provenance, and extraction tooling.