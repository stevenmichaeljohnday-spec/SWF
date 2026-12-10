# CP367 — Native Exhibition and approved UI integration (10 December 2026)

Parent: CP366C, Golden Master unchanged. Cumulative native ZIP: `SWF_CP367_Native_Exhibition_and_Approved_UI.zip` delivered in ChatGPT; the GitHub repo is an engineering record and does not yet contain the full 198 MB engine package.

## Implemented in native C/SDL2
- Complete 18-entry Exhibition catalogue on the real 320x240 native screen. Existing Tag Team, Royal Rumble and WarGames paths are the only three enabled; 15 undeveloped match types render grey and cannot be selected or launched. Malformed/direct-disabled route attempts are rejected.
- Correct four-mode physical layout and route: Arcade top-left, Exhibition top-right, Story Mode bottom-left, Titan Towers bottom-right.
- Load and render the exact approved full Game Mode Select composite via libpng at runtime, preserving the entire image without cropping/stretching, and a separate focus outline.
- Load and render the exact approved six-logo Royal Rumble Exhibition image as **one** selectable variant tile, not six. Original approved PNG bytes retained byte-identically in `data/ui/`.
- Stock Arcade Game Select remains in place; no synthetic tournament match results.

## Checks
- Full Clang native executable rebuild: pass.
- LLVM ASan/UBSan: Exhibition/cursor guards, approved PNG decoder + framebuffer guard pixels, hub navigation, CP365 tournament, CP366 donor adapters, CP362 and CP363 WarGames targeted checks: pass.
- Native 320x240 rendered acceptance: **10/10** scenarios across menu navigation, mode routing, grey catalogue, focus, and Royal Rumble art.
- Golden Master 1200-frame selftest unchanged: `74c7ed06cbd31352`.
- Cumulative ZIP: **2,886** entries; **2,840** inherited entries bytewise-equivalent by CRC and size; no unexpected inherited changes; ZIP CRC validation passed.

## Open
- Original boot-animation-to-menu seamless trigger and persistent soundtrack have **not** been implemented. Main menu currently available through `WF_FRONT=super`.
- Real IC 1990 / WM IV native match launch, result recording and full cinematic flow still outstanding; #31 remains open.
- WarGames presentation clipping and long-match stall remain; WarGames availability is not a verified full gameplay pass.
- Exhibition font/menu is deliberate functional placeholder pending final user art; physical user-controller/audio acceptance remains outstanding.
- LLVM/Clang available; CLAM not installed.

Mainline CP367 preserves original history and approved design.