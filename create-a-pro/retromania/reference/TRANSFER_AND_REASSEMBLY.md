# Super WrestleFest — CP510 RetroMania verified transfer and reconstruction

**Reference-only donor library closure.** All 25 approved wrestler geometries are unchanged. No playable slots, gameplay/engine modifications or changes to Golden Master, CP380 Arcade Master or Royal Rumble.

The complete original private archive is **142,284,365 bytes**, SHA-256:

`e3bae4f56d3632893bcc8b501413b70082279bfc845150532d60202bab173009`

The complete archive exceeds the Google Drive file-transfer size limit and is mirrored in three **raw, sequential byte parts**. These are **not individual ZIP files**.

| Order | Google Drive | Bytes | SHA-256 |
|---|---|---:|---|
| 1 | https://drive.google.com/file/d/1hcccgm0ZBJLkGDkFaUtruUwLdLWlN-2a/view | 50,000,000 | `1a1b171e87659d1e8c8e006cac6e85dce8c29e236309d2a19c23c22e1e847ea8` |
| 2 | https://drive.google.com/file/d/1DV4LDaZTwULS_ZrPisY_36PtBkmhQljT/view | 50,000,000 | `d849cef5b350746af2add448ef229865950b5121b5ad2b8c9024c97f9064174a` |
| 3 | https://drive.google.com/file/d/1QWGFFoogz-5rfIcxYxqfmXBLYth-th7A/view | 42,284,365 | `00b66179576b39c31022faea33ded1fbabf8bd84e76c9c7e11754067be2b9976` |

Google Drive may append `.bin` to parts 2 and 3. Use the actual downloaded filenames in the following command, or rename them to the names below.

## Reassemble on macOS / Linux

```bash
cat SWF_CP510_Approved_RetroMania_Archive_01_of_03.part \
    SWF_CP510_Approved_RetroMania_Archive_02_of_03.part.bin \
    SWF_CP510_Approved_RetroMania_Archive_03_of_03.part.bin \
    > SWF_CP510_FINAL_RetroMania_Donor_Library.zip
sha256sum SWF_CP510_FINAL_RetroMania_Donor_Library.zip
unzip -t SWF_CP510_FINAL_RetroMania_Donor_Library.zip
```

## Reassemble on Windows (Command Prompt)

```cmd
copy /b SWF_CP510_Approved_RetroMania_Archive_01_of_03.part+SWF_CP510_Approved_RetroMania_Archive_02_of_03.part.bin+SWF_CP510_Approved_RetroMania_Archive_03_of_03.part.bin SWF_CP510_FINAL_RetroMania_Donor_Library.zip
certutil -hashfile SWF_CP510_FINAL_RetroMania_Donor_Library.zip SHA256
```

The checksum of the three remotely downloaded parts, concatenated in this order, was independently verified to match the final archive checksum above. The ZIP has passed CRC verification. Its **1,770 SHA-256-indexed components** cover 846 original and 846 approved-geometry sprite sheets, 25 unchanged approved standing sprites, original bank, source indexes and authored-rate metadata, and eight static source scene reference packets.

Original source authored-rate metadata is **not** authenticated live gameplay timing, and same-actor naming does **not** certify attacker/victim animation synchronisation. The full CP482 source texture master remains an explicitly referenced separate dependency: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q .

GitHub CP510 source: https://github.com/stevenmichaeljohnday-spec/SWF/tree/cp381-create-a-pro/create-a-pro/retromania/reference
GitHub CP510 successful CI: https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49579392555