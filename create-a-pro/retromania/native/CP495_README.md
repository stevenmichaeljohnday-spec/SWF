# CP495 — actual `eng_update` observer, isolated Golden Master build

## Substantive integration

This is the first opt-in hook installed directly at **all three** actual
`eng_update(&st)` entrypoints in the Golden Master `native/src/main.c`.
It captures real `eng_state` before/after snapshots, without substituting a
synthetic engine. It uses a verified copy-only patch generator:
`cp495_apply_host.py --golden-native /path/to/private/native --output-native /new/path/native`.
The patch generator rejects unknown revisions, repeat application, and any
source/destination directory overlap. Default build has instrumentation
compiled but disabled; no source asset is inferred to be approved.

`SWFRM_OBSERVER_TRACE=1` enables read-only frame audit. The callback can be
independently attached to the CP494 `swfrm_live_bridge` by calling
`swfrm_host_live_attach`. That adapter enforces CP494 evidence and actor
bindings and refuses Rumble/unsafe scenes without changing `eng_state`.
Any callback that mutates `eng_state` has its native writes repaired from
an immediate post-`eng_update` snapshot. A failed observer never rewinds
or skips the original native simulation. Counter overflow detaches telemetry
and still invokes `eng_update`.

## Verified private Golden Master build (15 December 2026)

- Rebuilt an isolated copy of the **actual CP125 native executable** against
  the original `engine.h`, original game sources, SDL2 and original paks.
- Original `--selftest --frames 1200` output equals opt-in-hook and disabled
  outputs *byte-for-byte*. Exact digest `74c7ed06cbd31352`.
- `WF_TRACE=15`: **4,800 per-wrestler frame records** are identical with
  instrumentation on and off, with **no missing or altered object states**.
- Enabled observer: **1,200 native frames, 1,200 accepted, 0 refused,
  0 repaired**. Default Golden Master and CP380/Royal Rumble were not edited.
- A compiled positive diagnostic **runs the CP494 source sidecar through the
  CP495 host callback**. At native step 22 it preserves donor steps 22 and 23
  and both typed contact events. Native HP stays unchanged; source shadow
  health changes under *synthetic test-only* damage approvals.
- Strict Clang, ASan/UBSan and LLVM IR run on both host and sidecar against
  actual original `engine.h`. CI uses labelled **public CP494 test fixture**
  rather than distributing the user-owned Golden Master header/source.

## Boundaries

This adds a **real opt-in production frame observer** and a callable route
into the source-authenticated sidecar; it does *not* enable damage or replace
native match rules. No original GameMaker per-move runtime timing/contacts are
certified from a sprite name or resource default. The default observer reports
actual native frames but does not auto-attach unreviewed donor assets.
Source artwork, Golden Master, CP380 and Royal Rumble remain unmodified.

## Reproduce (with user-owned original native source)

1. Run `python3 cp495_apply_host.py --golden-native /path/to/native --output-native /tmp/cp495-native`.
2. From `/tmp/cp495-native`, rebuild using its supplied `rebuild-swf.sh`
   and your available SDL2 include path.
3. Compare `./wfengine --selftest --frames 1200` to
   `SWFRM_OBSERVER_TRACE=1 ./wfengine --selftest --frames 1200`.
4. Compare `WF_TRACE=15` state traces with and without the opt-in observer.

No proprietary game source, ROM, sprites or original GameMaker bytecode are
included in the public development branch.
