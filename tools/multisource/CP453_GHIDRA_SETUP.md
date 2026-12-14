# CP453 Ghidra reconnect and offline review

Requested: Ghidra use during Superstars sprite recovery.
Status: no local installation or connected plugin; container GitHub release download failed with DNS error.

Official source: https://github.com/NationalSecurityAgency/ghidra/releases/tag/Ghidra_12.2_build
Version: Ghidra 12.2 (published 22 October 2026). Asset: ghidra_12.2_PUBLIC_20261016.zip.

To run on a workstation with Ghidra installed:
1. Install the official package and confirm Java version supported by its release notes.
2. Use the SHA-256 verified `/wwe17/wwe17` ELF from the **private** CP453 ZIP, not a copy fetched from an unverified website.
3. Export `GHIDRA_HOME=/path/to/ghidra_12.2_PUBLIC` (the directory containing `support/analyzeHeadless`).
4. Run `bash ghidra_reconnect.sh /path/to/recovered/wwe17` from the directory containing the audit Java file.
5. The Java audit prints imported architecture and memory blocks. It does not automatically discover ROM animation tables or certify wrestler-specific moves.
6. Before interpreting MAME 68000 tables, independently confirm the firmware's non-identical ROM CRCs and proper memory layout. Avoid merging Basic Fun variant offsets into canonical arcade references without proof.

The source code was inspected in preparation; this headless workflow was **not executed** in CP453.
