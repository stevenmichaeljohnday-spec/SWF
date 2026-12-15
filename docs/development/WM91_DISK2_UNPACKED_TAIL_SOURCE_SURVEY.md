# Amiga WrestleMania Disk.2 secondary raw-graphics survey (unverified)

**Not an approved sprite sheet.** Follow-up to the 12/12 exact backward-LZ block extraction.

After the four verified 91,032-byte Disk.2 outputs, a separate original disk tail remains:
- last checked LZ packed block begins `0x35c00`, ends `0x452d4`; disk size is `0xc6c00`.
- source regions around `0x54000–0x64000` show comparatively low entropy (roughly 4–6 bits per byte), distinct from earlier packed LZ graphics (~7.2 bits per byte).
- source region `0x68000–0x80000` shows higher entropy (roughly 7.5–7.9 bits per byte).
- source region `0x84000–0xc6c00` again has low entropy (roughly 3.8–5.1 bits per byte), with repeated 16/32-bit plane patterns and **recognisable parts of wrestler silhouettes when inspected as candidate 1bpp graphics** at particular widths, most clearly around offsets `0x84000` and `0x90000`.
- **No claim yet:** the source layout/bitmap stride, mask vs colour planes, frame offsets and wrestler identities have not been verified against the game renderer. The raw diagnostic 1bpp graphics may represent masks or further source-frame banks; they must not be presented as complete idle poses.
- The original disk bytes are recoverable using user's **original Drive archive** https://drive.google.com/file/d/1ELuK0SnQz334QQa0yLZ-RO7b6uwbw_g3/view . No ROM copied into GitHub.

## Next evidence gate

Trace 68000 call sites that consume these raw disk sections, confirm their record/stride metadata, and combine only source-defined segments into full-body combat-idle frames. Use original index and palette data. Compare the frames to a genuine game runtime screenshot before visual certification. No artificial pixel regeneration, speculative costume edits or alterations to the approved European Rampage six.

This is **not** an additional Super WrestleFest main-timeline checkpoint and leaves protected Golden Master, CP380 and Royal Rumble untouched.
