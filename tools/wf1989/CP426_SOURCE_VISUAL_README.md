# CP426 original 1989 Superstars source artwork and critical graphics decoding correction
Date 2026-12-13. Original source evidence is based on the user-supplied Basic Fun Superstars US ROM, running offline through MAME 0.242 solely for reference. MAME is **not** part of the SWF native engine.

## Actual original source evidence
- The source game's real Hogan and Andre screenshots are in the CP426 user evidence checkpoint. A local Clang-built C compositor (CP423 `wf89_video.c`) also rendered both wrestlers from captured sprite RAM, palette RAM and corrected original 16,384 tile bank at original pixel resolution.
- Both wrestlers are displayed side-by-side at the **same 2x nearest-neighbour magnification**, without generative pixels. These are different moment/pose crops, NOT canonical max reach or collision measurements. Unreviewed overlap from other sprites may remain.
- Andre is visibly the giant in the black singlet. He is normally a non-selectable boss, so source RAM selection was modified solely to expose his animation in emulation. No ROM file bytes modified.
- Original selectable Hogan SELECT PLAYER artwork verified. Andre's independent authentic SELECT and HUD **not recovered**; do not fake or substitute.

## Material CP426 defect fix
Earlier `superstars_tiles.py` used low-bit-first indexing within source ROM bytes and low-first plane output weights. This produced **wrong wrestler pixels** despite passing synthetic tests. CP426 corrects both to MSB-first MAME bit indexing and plane bit significance 3-p. Verified against live captured palette/sprite RAM and full original tile bank. Repairs CP412 and CP422 regression fixtures. Diagnostic CP422 sprite atlas must be discarded.

## New architecture
- Atomic `wf89_actor_crop.py` accepts manually reviewed original 256x240 RGBA frame source, SHA256 provenance, two distinct wrestler identities and exact source ROIs; refuses tampering/unreviewed geometry. Produces review crops **only**, not pretend native gameplay poses.
- `wf89_sprite_bounds.[ch]` C source ROI alpha bounds; Clang 17, ASan, UBSan and LLVM IR tests. Ghidra checks compiled compositor/bounds symbol integration.
- Existing CP425 bulk/native art compiler remains available but not yet supplied with completely attributed genuine multi-frame character assets.

## Outstanding technical acceptance
Review actor tile/packet ownership across many original frames, recover authentic wrestler animation timing and complete portrait options, map natural Andre/Hogan collision geometry, create native independent wrestler packages, route SELECT/HUD, and **actually render inside SWF native engine**. No native original 1991 gameplay integration certified at CP426.
The commercial graphics ROMs are not included in public GitHub source.
Supplied ROM ZIP components pass their own CRC, but several differ from the canonical MAME expected ROM CRCs. Call this **Basic Fun supplied source build**, not verified canonical factory bytes. Protected Golden Master, CP380 master and Rumble untouched. Planning baseline 70%.

## Source identity correction
Early CP426 source compositor comparison mistakenly identified a **black-haired wrestler wearing red trousers** (Honky Tonk Man) as Hulk Hogan. This is incorrect and is explicitly superseded. The corrected source frame is the **blond wrestler in yellow trunks and red boots** at source ROI x70..114, y89..176 of the original 256x240 source compositor frame 920. Andre is at ROI x76..125, y66..168 in frame 1265. The downloadable corrected checkpoint contains the revised labelled comparison; do not reuse the misidentified draft.
