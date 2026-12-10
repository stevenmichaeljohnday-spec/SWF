# CP363 — consolidated native continuity and WarGames stall analysis
Date: 10 December 2026. Authoritative native game source is supplied separately in the ChatGPT checkpoint ZIP, **not** mirrored in this GitHub repository.

Lineage: protected CP125 Golden Master -> CP126–157 Savage native branch -> CP158–159 historical creative specifications -> intermediate transferred expansions -> CP347–353 consolidated native -> CP354, CP355, CP356, CP357, CP358, CP359, CP360, CP361 four-pillar hub -> CP362 result-return -> CP363 diagnostics. The six CP354 refresh ZIPs are transfer containers, not six gameplay revisions.

CP363 adds new read-only src/wg_activity.c/.h, a unit test, and WF_WG_ACTIVITY_TRACE=1 to differentiate unchanged HP, position, and animation state without modifying match rules or outcomes. Seed 6 at frame 8301: unchanged HP for 1800 frames; motion_idle=0, state_idle=788, held=0, moving=2. By frame 9600, HP unchanged 3099 frames and animation state 2087 frames. Ten actors remain active, two at 0 HP, some positioned at x=577 or x=1022. Genuine native capture shows wrestlers clipped outside camera. This is an unresolved visual and gameplay blocker.

Verification: clang build PASS, native protected 1200 frame digest 74c7ed06cbd31352 unchanged, CP362 native replay acceptance 6/6 PASS, CP363 unit test PASS and standalone UBSan PASS; clang static analysis zero findings. ASan cannot allocate shadow memory in current environment; CLAM unavailable. Full match acceptance NOT achieved.

Source provenance: CP362 contains all 2746 CP355A file paths; early CP125–CP159 notes were missing from CP362 and restored as reference-only in CP363 package. Standalone design files not supplied here: SWF_WrestleMania_IV_Design_Checkpoint.zip, SWF_Golden_Master_SNME_References(3).zip, SWF_WW3_Design_Addendum.zip, CP280 six split parts. Standalone CP361 not needed for active branch because integrated in CP362.

Next: reproduce and resolve ring-local opponent pathing/camera edge-stall **without synthetic damage or results**; verify real native visual frames and unskipped selection -> genuine match -> result -> Exhibition return on multiple seeds.
