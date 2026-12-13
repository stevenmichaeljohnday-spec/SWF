# Super WrestleFest — CP397: Native Paired-Composite Evidence

13 December 2026. Native staged engineering. **NOT an artist-approved or gameplay-released checkpoint.**

## CP396 runtime blocker resolved

The initial CP396 archive noted `data/gfx-edit/fg0.png` missing from the isolated native staging tree. The CP380 `src/video.c` documents the correct bootstrap: original user-supplied ROM graphics -> `wfengine --export-gfx build/gfx.pak`. The output `gfx.pak` is built from authentic ROM pixels; no generated/repainted substitutions.

Following this bootstrapping:
- Staged CP380 engine (Clang) 1,200-frame baseline: `74c7ed06cbd31352` — PASS.
- Exact same 1,200-frame digest for **original uninstrumented** `src/sprite.c` and **instrumented** CP396 `src/sprite.c` — PASS.
- Independent original/instrumented native `--headless --frames 1200 --shot ...` screenshots **byte-identical** (P6 320×240 SHA256 `ca20d69c366b77e904ea1f4909d2026b985307a509630f57bba9f9ec98702736`) — PASS.
- Visual inspection of the genuine native stock match presentation completed (ring, referee, wrestlers, crowd and HUD continuity). This is a stock frame review, **not** new-wrestler gameplay or combat fidelity signoff.
- All source archives and protected Golden Master remain read-only. The runtime bootstrap is stored in disposable staging, not uploaded to public GitHub.

## New CP397 native paired evidence

- Native `--headless --drive right --frames N --shot` generated authentic test-match frames at N=60,120,180,240,300,420. The source already contains the `right` scripted test driver; we did not change mechanics.
- Native trace at frame 120 identifies **actor slot 0 / original wrestler row 0**, `partner=2`, pose `32825`, composite row `1`, spriteram offset range `320..912`. The image visibly contains a two-wrestler lockup in the ring; this is verified source-rendered evidence rather than an animation reconstructed from tile images.
- Using the engine's existing `WF_ONLYROW` renderer filter, captured the original row-0 **two-wrestler composite** against a same-frame background-only render (`WF_ONLYROW=99`). The original code explicitly emits the partner inside the same composite. These two rendered sources are kept in this ZIP, not GitHub.
- Diff masks and half-open occupied bounds from real native P6 320×240 frames:

| Source frame | Composite foreground pixels | Combined occupied [x0,y0,x1,y1) | Partner traced |
|---|---:|---|---|
| 120 | 4,934 | `[109,65,228,166)` | actor 0 -> actor 2 |
| 300 | 4,817 | `[111,68,226,166)` | actor 0 -> actor 2 |
| 420 | 4,934 | `[109,65,228,166)` | actor 0 -> actor 2 |

- `tools/composite_gate.py` requires same original source format, authentic trace marker, trace partner for the matching frame, and nonempty foreground delta. It records SHA256 provenance and explicitly denies separate-body, collision/hitbox, and release certification. Five positive/negative tests PASS.
- The original native **numeric 1,200-frame regression is unchanged** with `WF_ONLYROW=0` and `WF_ONLYROW=99`. This establishes these filters did not alter that run's simulation digest.

## Constraints and blockers

1. The isolated mask includes **both** grapplers. It CANNOT be assigned to independent attacker/victim masks without additional native renderer attribution.
2. No actual gameplay engine hitbox/contact landmark data was measured against this combined mask; CP393's per-character contact acceptance remains closed.
3. Genuine single-frame grapple present, but no complete visual event sequence or new CAP0 wrestler combat is certified. All new character artwork still requires user approval; November 1991 remains the optic benchmark.
4. Royal Rumble, CP380 accepted release and Golden Master code are unchanged. All edits live only in the cloned staging source and draft Create-A-Pro branch.
5. CP395/396 historical database remains partial. No automatic website bulk ingestion or championship release authorisation.

## Reproduce

Original staged CP380 (not included in this ZIP) plus original gfx ROMs are required for source screenshots:

```bash
./wfengine --export-gfx build/gfx.pak
SWF_FRAME_TRACE=trace.jsonl SDL_VIDEODRIVER=dummy ./wfengine --selftest --frames 1200
SWF_FRAME_TRACE=trace_120.jsonl SDL_VIDEODRIVER=dummy ./wfengine --headless --drive right --frames 120 --shot full_120.ppm
WF_ONLYROW=0 SDL_VIDEODRIVER=dummy ./wfengine --headless --drive right --frames 120 --shot composite_120.ppm
WF_ONLYROW=99 SDL_VIDEODRIVER=dummy ./wfengine --headless --drive right --frames 120 --shot background_120.ppm
python tools/composite_gate.py --frame 120 --full composite_120.ppm --background background_120.ppm --trace trace_120.jsonl --out native_120_audit.json
python -m unittest discover -s tests -p test_composite_gate.py -v
```

`SWF_FRAME_TRACE` and CP396 instrumentation are required for the trace commands. Input artwork always remains authentic and is never retouched. `native_1200_3x.png` is nearest-neighbour enlargement only; source renders are preserved byte-for-byte.

## GitHub / Drive

Public-safe tools, gates and CI belong on existing **draft** `cp381-create-a-pro` / PR #37; private screenshot evidence, ROM contents, `.pak` and mask outputs remain in Google Drive checkpoint ZIP. Do not merge to `main` without full visual approval.
