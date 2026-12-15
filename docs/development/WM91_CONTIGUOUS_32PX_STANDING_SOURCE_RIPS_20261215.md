# Ocean WWF WrestleMania 1991 — contiguous source-index sprite windows (15 Dec 2026)

Four **source-derived complete-figure artwork windows**, each at original 32×72 resolution, have been recovered from the four backwards-LZ-unpacked Disk.2 91,032-byte banks. This replaces the earlier invalid two-part sprite composites with contiguous native pixels. **These are not validated named character idle frames**; no bank has been reliably identified as Hogan, Ultimate Warrior, or British Bulldog, and the active runtime palette is not demonstrated.

Source-original pixel geometry: four 32-bit Amiga bitplanes per 16-byte scanline. Start row 600, height 72, byte offset 9600 into each 91,032-byte decompressed bank. Four independent native-index streams (2304 bytes per bank), verified bit-for-bit between Clang C11 decoder and independent NumPy reference. Original indexed PNGs 32×72, transparent index0. Palette preview taken from one real Disk.1 table at offset 0x36bc; table-to-bank mapping is provisional.

**Artifacts**: 
- [Google Drive donor ZIP](https://drive.google.com/file/d/10KierXm-o6FhsNpAj9ILTvu90CW4bqU8/view)
- [Google Drive contact sheet](https://drive.google.com/file/d/1yp8KJLcp44VzMKH05vV8PqiKHiVEL1Zm/view)
- ZIP SHA256 `bac629419493df3cbbaf5367f47777a2dbd9c4ed77da87da8ef3770afbfd6ca2`.
- Code: `tools/donors/ocean_amiga/wrestlemania_1991/wm91_planar32.c`. Original private copyrighted game disk data not committed to public GitHub.
- Source IDs: original Drive file `WWFWrestleMania_v1.0_0205.lha`, source Disk2 blocks at offsets 0x000000, 0x012c00, 0x024400, 0x035c00.

**Next verified evidence required**: trace game's original Motorola 68000 graphics frame tables/palette selection and cross-check with original gameplay screenshots; independent bank identities and runtime palette remain unresolved. Previous repository CI's Ghidra job analysed a **native surrogate C scanner**, not original game binary: do not misrepresent that as validation of sprite runtime. The contact sheet is **source-only**; it must not be put into the approved Sprite folder or implemented into engine without owner acceptance.

This is an isolated donor workstream, not a mainline CP. Golden Master, CP380 and Royal Rumble unchanged.