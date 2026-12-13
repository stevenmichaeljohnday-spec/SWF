# Super WrestleFest — CP396: Native Frame Trace + Historical Reference Integrity

Date: 13 December 2026. **Draft, development-only checkpoint.**

## 1. What is actually implemented

### Native observation path (real CP380 source, cloned staging only)
- Reconstructed native CP380 engine from all six archived source volumes, extracting 220 engine/header/runtime files before building, then required build tools and SDL2 headers from user-supplied SDL2 archive.
- Integrated a **read-only, opt-in sprite-emission observer** at two genuine native code paths in `src/sprite.c`: `emit_obj()` (apron/list 4 and rope-lean/list 2), and the front-ring sorted wrestler emission loop. Every captured event stores frame, actual actor index, wrestler package row, paired actor index, pose word, native `sx/sy`, before/after spriteram record count and composed partner row.
- `SWF_FRAME_TRACE=/private/path/trace.jsonl` enables bounded (50,000 events), versioned JSON Lines. Without the variable, the observer creates no files, and cannot alter object, pose or sprite data. It deliberately does NOT infer hitboxes or pixel contact.
- Genuine staged CP380 source compiled and linked using Clang with instrumented module. **A live selftest could not start** due missing original `data/gfx-edit/fg0.png`; no `1200-frame digest`, real match capture or visual gameplay pass is claimed. Do not synthesize this image or substitute an unrelated scene.
- CP396 native C unit and ASan/UBSan tests pass. Clang LLVM IR retained.
- `integration/CP396_sprite_trace.patch` is a reversible exact-context unified patch targeting CP380 native `src/sprite.c`. The pristine source SHA-256 is listed in `evidence/source_integrity.json`. Verify with `patch --dry-run -p1` from a clean staged CP380 directory; then copy `native/frame_trace.[ch]` into `src/` and rebuild with Clang.

### Historical reference database
- Preserved all five CP395 source title lines and 22 reign seed records, without rewriting or silently correcting original dates.
- Added **lossless SQLite schema migration** for source provenance, permanent wrestler identity, aliases, historical gimmick configs, LOD team members, reviewed event claims and explicit pending artwork approvals.
- Registered 10 source references (including 5 original lineage pages); four source references labeled reviewed for their general page-level content, **not** blanket approval of every historical reign. All 22 CP395 reigns remain `seed` pending item-level review.
- Added two supported SummerSlam 1991 claims from official WWE event results: Bret Hart defeated Mr. Perfect for the Intercontinental title; Legion of Doom defeated Nasty Boys for the World Tag Team title.
- Deterministic historical as-of query distinguishes `DATED_HOLDER`, `TRANSITION_DAY`, `UNKNOWN`. Empty coverage is never equated with title vacancy. Explicit date-only transition ambiguity retained.
- Atomic offline JSONL import accepts sources and claims, with required source URLs and review statuses. **No automatic website crawling/scraping is claimed.**
- Added read-only C11/SQLite title lookup interface for prospective native-engine integration; this does not yet affect campaign title allocation or user-facing game rules.
- Five Python tests + optimized/sanitized C title boundary tests pass; LLVM IR retained. Pending artwork approval never turns approved automatically.

## 2. Immutable protections
- 1991 November **visual style benchmark** for all new content.
- User holds sole final artistic approval: no generated sprite, costume, portrait, arena, cinematic or reference photograph is implicitly accepted.
- Protected Golden Master, approved CP380 archive and Royal Rumble code are unchanged. `CP380_staged/` is an isolated, disposable build copy; it is not included in this ZIP.
- CP381 Create-A-Pro remains a **draft GitHub PR**; no merge to main.
- Source images, ROMs, private artifacts are not uploaded to public GitHub.

## 3. Engineering evidence and limits

1. CP380 native executable Clang link succeeded (`evidence/native_build_summary.txt`).
2. CP380 runtime validation blocked on missing authentic `data/gfx-edit/fg0.png` (`evidence/native_runtime_blocked.txt`).
3. Optimized + sanitizer tests of the native trace and historical SQLite boundary succeeded (`evidence/local_regressions.log`).
4. CP392/393/394 numerical tests remain separate engineering foundations. CP396 does not certify in-game frame contact.
5. Historical database remains partial and manually reviewed; comprehensive alumni / title-history import and permanent CP387 ID mapping outstanding.

## 4. Reproduce

```
python3 history/reference_v2.py migrate
python3 history/reference_v2.py asof 1991-11-15
python3 history/reference_v2.py search Macho
python3 -m unittest discover -s tests -p 'test_reference_v2.py' -v
clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic native/frame_trace.c tests/test_frame_trace.c -o /tmp/trace && /tmp/trace
clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic native/title_lookup.c tests/test_title_lookup.c -lsqlite3 -o /tmp/titles && /tmp/titles history/reference.sqlite
```

### GitHub
`github_export/` contains all corresponding **public-safe** source and a Clang/LLVM workflow, with paths ready to commit to the existing `cp381-create-a-pro` draft branch. Binary `.sqlite`, original graphics, ROM data and large archives must remain outside GitHub. The public CI rebuilds the small historical seed database from `build.py` and performs migration/test cases.
