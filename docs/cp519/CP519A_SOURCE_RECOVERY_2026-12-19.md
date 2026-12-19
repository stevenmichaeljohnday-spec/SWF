# CP519-A source recovery — 19 December 2026

CP519 remains open. Bulldog 62%, game 70%. Reused the existing source reference index (27,991 rows), not a new move catalogue. No production change or new artwork.

- WrestleFest 1991: 12 stock tile sheets, paired tile/pose metadata, 4,536 actor-specific pose records, 200 animation catalogue entries (143 move, 43 reaction, 13 state, 1 other).
- WrestleFest 2012: recovered the exact CP442 nested 38-actor bank (23,339 PNGs); 60,667 nonplaceholder ordinal references found; 40,755 placeholder ordinal references retained as gaps.
- RetroMania: CP482 four parts and assembled archive match recorded checksums; archive CRC verification passed. 98 texture members; 128,439 atlas frame references resolve by member path. Recovered 846 original and 846 geometry-treated sheets via CP506/508, and CP509 authored timing. All 11,541 geometry reference frame-hash metadata entries agree with original-sheet manifests. This does not certify roles, synchronization, or native timing.
- WWF Superstars 1989: CP453 original ROM and raw tile atlas, CP461 review of 67 observed runs, CP462 identity delta recovered. CP460 original capture archive not located via historical folder, exact-name search or CP475 manifest; no invented pose labels. CP519-A remains partially open.
- Restored saved Aseprite 1.3.18.7-dev CLI, verified approved 52x94 RGBA PNG roundtrip and native editable project reopening pixel-exact. No new art.

Private recovery evidence package: CP519A_Source_Recovery_Delta.zip, SHA256 a4da0c94e56da7d46cf32393bf8b84ed907433e18199b74a0160f060d0376440. Contains additive source-resolution SQLite, reproducible coverage script, report and reference evidence. Private source art and binaries remain outside public repository. Counts refer to reference ordinals rather than distinct poses. No camera, protected masters, modes or mechanics changed; WCW deferred. Next: close the Superstars source gap where recoverable and prepare canonical pose catalogue without assigning unsupported semantics.
