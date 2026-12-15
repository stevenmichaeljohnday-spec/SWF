# CP422 — Original 1989 Superstars eight-wrestler batch foundations
Date: 2026-12-13. PR #37, continuing CP421. This is a **source / architecture checkpoint**, NOT eight integrated wrestlers.

## Genuine ROM recovery from supplied files
- The user-provided Basic Fun WWE Ultra 17 firmware ZIP includes an IMG with embedded individual ZIP/deflate ROM components.
- Six authentic Superstars *sprite* ROM components independently recovered and CRC-verified: `c951.114`, `24j4-0.115`, `24j5-0.116`, `c950.117`, `24j2-0.118`, `24j3-0.119`.
- Their concatenated source sprite region is 2,097,152 bytes, SHA256 `c516904612075c2560fc497145968dd5f5951acba51341f96471f2c63a753bec`. The existing `superstars_tiles.py` MAME-Technos 4bpp layout decodes **16,384 indexed 16x16 tiles**; 16,271 have at least one nonzero pixel. The indexed greyscale is diagnostic, not genuine game colour.
- A wider fourteen-filename embedded ZIP-header probe verified **11 of 14** ROM payloads by decompression and CRC. Three (`24a9-0.46`, `24aa-0.58`, `24ac-06.34`) did **not** pass standalone deflate extraction from the recovered image; do not represent the fourteen as fully verified. Six sprite components needed for the sprite tile atlas are good.
- No donor commercial artwork or ROM bytes are committed to GitHub. Local evidence includes the original sourced diagnostic tile atlas and CRC inventory.

## Eight known identities
Hulk Hogan, Randy Savage, Ultimate Warrior, Big Boss Man, Hacksaw Jim Duggan, Honky Tonk Man, Ted DiBiase, Andre the Giant. The original game has six selectable wrestlers, plus Ted DiBiase/Andre boss opponents; the latter two can become independent Super WrestleFest identities if the source art is reconstructed. Other identities may become verified period costumes rather than duplicate playable wrestlers.

## Native and factory development
- `wf1989_batch.[ch]`: independent actor identities, allocated slot validation, independently measured 2D source/body/contact dimensions, separately trackable source scale, body class (including Andre's GIANT class) and six mandatory readiness signals.
- **Andre rule:** giant is never a synonym for 'standard wrestler enlarged by arbitrary factor'. The source's natural authored body dimensions must be measured and remain wider/taller; collision bounds require separately approved measurements.
- `superstars_batch_stage.py`: auditable eight-wrestler batch manifest, full validated sprite sheets / poses / palettes / SELECT avatar / HUD, role-dependent image paths, duplicate slot rejection, original content SHA256, traversal defence and atomic output staging. Reports pending actors explicitly; never auto-fills art from other identities.
- Test fixtures use made-up dimensions/images only to verify the pipeline. They are NOT certified Superstars assets, calibrated scales or production slots.
- Local Clang C11 strict -Wall -Wextra -Werror -pedantic, ASan and UBSan batch test passed, Python batch staging test passed, LLVM IR emitted. GitHub Actions/ Ghidra status must be checked separately.

## Existing protection
No Royal Rumble, Golden Master, CP380 master, original combat handler or existing native wrestler artwork changed. No production Superstars avatar/HUD/character slots yet. No cross-library match signed off; project planning 70%.

## Immediate remaining blocker
The source's palette banks, assembled moving poses, actor ownership and portrait crops must be derived from *emulated original game frames / verified composed sprites*. Raw bitplanes are not already finished wrestler sprites. Recover first authentic André/Hogan comparison; then bulk-stage all eight at once, using native visual proof.
