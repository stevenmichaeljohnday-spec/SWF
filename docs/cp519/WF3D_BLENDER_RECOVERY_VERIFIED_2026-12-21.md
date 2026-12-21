# WF3D Blender recovery — verified 21 December 2026

Blender 4.5.3 LTS Linux x64, original archive SHA-256 `975c58fcb244273838534bba771e64ad87739216b0f9b39a888531a49a72d845`. Permanent Drive recovery folder ID `1-pc-AAOPGS9A423Ogml5N6eC3ecrwyGO`. Four ZIP wrappers below 100 MiB plus manifest. Drive metadata readback confirmed all five sizes, parent folder and SHA-256 digests equal to source GitHub artifact digests. The locally materialized identical ZIPs were opened and every payload checked against the manifest; ordered concatenation SHA-256 exactly matched the original. Existing local Blender executable returned 4.5.3 LTS. No independent fresh Drive download was necessary for this checksum-based verification.

|File suffix|Drive ID|ZIP SHA-256|
|---|---|---|
|00|15zmCD4Bqgzfhcjvk4fUB-ae0fSnTYQjI|1bb8dbbbe130cfa28896875811f8c3c410bac418c0cb2c8881b0b15c56d07381|
|01|123-nozisJhKKoztBbRRSCmmYDx_uLG6-|23c07232c4de7550095113ac6654aa970922c98a53086810d080a70501c843f1|
|02|1Io5l0RBt0CCGxXdEaNE_dp4Jv0iaaI4P|2fec245f0beea60bc6e83acd780f17466380f868ca29480a9cb41fe3a498cd1f|
|03|1YIj7BDVLtEQciGmqCLoUMB410hxPL5Kn|be9d6f0a7f04414a1dcbedb79812b341a9869847a452f46e5d0ea258974af541|
|manifest|1KNW9iaS8Jo3CIkeY_NX08i4Oo80WFH8n|7006aaff7048a77b61553b7090b7c10b82e27a048411658ceb5d13df082aae48|

Recovery: fetch each `SWF_Blender_4.5.3_recovery_*.zip` by ID into an empty directory; verify ZIP digests above; unzip all five; run `sha256sum -c SHA256SUMS`; concatenate in order `cat blender.part.00 blender.part.01 blender.part.02 blender.part.03 > blender.tar.xz`; verify full hash above; `tar -xJf blender.tar.xz`; `./blender-4.5.3-linux-x64/blender --version`; execute headless smoke test before use. Original upload remains untouched. No game code, art or production branch merge.

Workflow evidence: run 50731055741, commit eb7c6d98adca2c10a4f5527c7eaa3cf7878836bc. Earlier direct reacquisition run 50730735558 failed HTTP 403; repack of verified prior artifacts solved it. This closes Blender transfer/storage issue, not WF3D artistic validation. CP519 remains paused pending next instruction.
