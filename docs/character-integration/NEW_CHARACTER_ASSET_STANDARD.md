# Super WrestleFest — new-character asset standard
Adopted during CP519, 17 December 2026. Applies to future roster additions and alternate configurations within the existing Wrestler Factory / Universal Move Library. Reuse accepted assets; do not reopen existing wrestlers or modes just to populate this record.

## 1. One record per wrestler/configuration
Copy the following lightweight template. Link existing authoritative assets rather than duplicating them. Record unknowns as pending, never invent completion.

| Field | Required entry |
|---|---|
| Identity | Stable person ID, canonical Player Select identity/name, default configuration, stable gimmick/configuration IDs, exact configuration display name (including articles), era/attire |
| Gimmick Select (where applicable) | Existing approved alternatives belonging to the same person: costume, era, gimmick/persona or name; eligibility, default and configuration-specific asset/moveset routing. Not applicable when only one eligible configuration exists. |
| In-ring master | Approved source, hash, native dimensions, palette/alpha, foot anchor; approval state |
| Player Select portrait | Source reference, existing gallery slot reference, native dimensions/crop/palette/background, asset path and status |
| In-match HUD portrait | Source reference, existing HUD slot reference, native dimensions/crop/palette/background, asset path and status |
| Presentation routing | Correct name, portrait/selection/HUD mappings; existing entrance and victory assets where used; separate title/name layers |
| Geometry | Approved visual proportions; height/weight metadata, reach, contact, depth and paired anchors separately |
| Movement/reactions | Authored idle, walk, run, turn, strikes, damage, falls, recovery and relevant transitions; pose origin, duration and loop |
| Moveset | Standard shared mechanics, individual moves, signature/finisher, attacker/recipient pose references and timing; explicit temporary substitutions or unavailable moves |
| Gameplay | Independent actor binding, inputs/AI, selection, match progression and finish; verified versus existing roster |
| Evidence | Private asset/reference links and hashes, native gallery/HUD/match captures, test results, outstanding items and acceptance |

### 1a. Identity hierarchy and conditional Gimmick Select (existing scoped requirement)
- Player Select represents the underlying wrestler/person once; alternative gimmicks are configurations of that same person, not duplicate roster entries merely because their costume, era, persona or name differs.
- Where multiple eligible configurations exist, expose them through the existing Gimmick Select concept after Player Select. Where only one eligible configuration exists, proceed directly with it; do not introduce a redundant screen.
- Each configuration has a stable key linked to the stable person ID, its own exact display/gimmick name, era, costume and applicable presentation assets. The selected configuration determines the correct HUD/name, in-ring artwork, entrance/victory presentation and any genuine moveset, animation or geometry differences. Reuse approved common assets/mechanics where appropriate; do not force duplication or change the underlying identity.
- Respect existing mode/era eligibility and previously scoped Gimmick Select behavior. Record default and applicable alternatives, or explicitly mark not applicable/pending; do not invent additional gimmicks or reopen accepted selection flows.
- Validate the selected configuration persists into the match and that single-configuration wrestlers bypass Gimmick Select. This is an explicit carry-forward of existing scope, not a new mode or checkpoint.

## 2. Two distinct portrait assets, one original visual language
- Player Select: match the actual existing WrestleFest gallery artwork and composition. Measure a known stock slot before preparing output. Use the supplied reference to create the portrait at the native target dimensions and verify it beside existing portraits.
- HUD: match the actual in-match portrait slot, including its crop, native size, pixel clusters, limited colours, shading, silhouette and small-size readability. Verify in a genuine running-game HUD next to a stock portrait.
- Preserve the supplied reference photograph's likeness, era, hair and attire. Render authentic 1991 arcade pixel artwork, not high-resolution illustration with pixel effects. Existing game art is the style authority, not a generated poster.
- No invented frames, logos, nameplates, flag backgrounds, belts or decorative effects. Retain reference accessories only where appropriate to the original slot and approved configuration. Use existing UI and game text rendering, not text baked into portrait pixels.
- Derive dimensions, palette constraints, masks and layering from the real target slots, rather than guessing a universal resolution. Native-sized assets are the deliverable. Enlarged nearest-neighbour previews are for inspection only.
- Keep approved originals immutable; store private references and derived artwork on Drive, not public GitHub. Store text manifests and code in GitHub.

### 2a. Directional idle master and sprite-pack integrity
- Mandatory for every incoming wrestler and new gimmick/attire configuration: establish and visually inspect both left-facing and right-facing idle artwork in the actual native renderer before extending its sprite pack. Correct unintended pixel loss and seam defects before movement authoring. A successful pixel-exact render alone is not artistic acceptance.
- Record per configuration whether each pose uses an approved mirrored source or explicitly authored directional variants. Mirroring is the normal arcade convention and may be accepted even for asymmetric attire. Use direction-specific artwork selectively when reversed lettering or other asymmetry is particularly distracting; do not automatically double the entire animation library. Both directions must be visually sound regardless.
- Track source references, asset IDs, dimensions and per-direction anchors. Resolve facing explicitly, preserve the same wrestler identity, and reject missing required variants rather than silently substituting unrelated art.
- Inspect both directions at native size and enlarged nearest-neighbour scale: silhouette continuity, under-fist/limb edges, unintended alpha gaps, detached pixels, seam integrity, costume details, visual ground line and native contact alignment. Preserve legitimate negative space.
- Carry the approved directional treatment into movement, strike, reaction and paired poses; verify transitions and facing changes. Do not impose a blanket zero-overlap requirement during intentional contact.
- CP519 Bulldog: residual repair 2 visually approved by the user, 17 December 2026. Standing integrity accepted in both mirrored facings; corrected candidate is now the approved animation basis. Direction-specific costume artwork remains optional, not a requirement to double the sprite library. Original and first repair retained unchanged. See docs/cp519/CP519_RESIDUAL_PIXEL_REPAIR.md.

## 3. Acceptance without unnecessary gates
Separate source recovered, artwork approved, native integrated and match tested. Show actual game captures at native scale (optionally nearest-neighbour enlarged) for both UI contexts. Check display name fits without clipping or gratuitous abbreviation. Verify no other wrestler's identity/art is silently substituted. Preserve accepted art and gameplay. Presentation work can progress alongside gameplay; missing polish need not block an explicitly scoped internal match test. No extra checkpoint solely to complete paperwork.

### 3a. Mandatory source lookup and continuous improvement (18 December 2026)
- Before new movement, reaction, grapple, signature or finisher artwork, search the recovered Universal Move Library source references across every relevant source. See [CP519 source recovery](../cp519/CP519_ANIMATION_RESOURCE_RECOVERY.md), including the durable Drive lookup pack. Reuse existing original/derived source references, geometry, motion and paired-event work before new authoring or extraction. Record source IDs, performer/recipient evidence, source tier, exact frame references and timing limitations.
- Golden Master remains native mechanic/style authority; use the existing UML event/import interfaces. Source clip order, available frame counts and geometry approval do not alone certify native contact, timing, roles or gameplay. Validate via real native integration.
- Continuous improvement is retrospective as well as prospective: where new work establishes better anatomy, silhouettes, shading, proportions or landmark alignment, propagate applicable visual improvements to earlier sprites and wrestlers as development proceeds. Preserve approved originals immutably, maintain identity and approved mechanics, and avoid unnecessary wholesale rework. Bulldog mat redraw is accepted to continue with iterative polish, not deferred or final-locked.
- Do not restart existing extraction pipelines or create a parallel move library. Preserve WCW deferred scope and all protected masters.

## 4. CP519 worked record — The British Bulldog
- Exact display name: **The British Bulldog**. Uppercase only if the existing UI renderer uses uppercase. Preserve the article.
- Configuration: SummerSlam 1992-era Union Jack attire; production identity keys pending confirmation. Other applicable approved Bulldog configurations belong under his existing person identity at Gimmick Select; none added or assumed by this record.
- In-ring production and animation master: **only** the user-approved final corrected Bulldog standing sprite shown in native gameplay against Hogan (Repair 2), 52 x 94 RGBA, Drive https://drive.google.com/file/d/1gK725J16tGieh4e4u18Kloz7xlKpHvzD/view ; SHA256 636d3b9ce83538cc8ffcace37d46f5b83ab1fb35e6752066723b7d7d61f563ef. Verified standing renders and visual acceptance; full production gameplay integration incomplete. The pre-repair V4 at https://drive.google.com/file/d/140uUSZ-ZwwpOE3B63HxdgLpedTttMaHy/view (SHA256 7c79c368cb2ff22d7703169baa61deb94ebbe9149bdb963dc6bf39f9fad68a83) is immutable historical provenance only; never select it as a development master. Reject incorrect inputs with the production checksum guard in the Aseprite verification branch.
- Player Select reference: user-supplied 1992 promotional photograph with thumbs-up, open Union Jack cape and Intercontinental belt at waist (IMG_4840.jpeg). Proposed assignment based on composition; portrait must match original gallery, not a promotional card. Reference supplied in CP519 chat; durable private link not yet recorded.
- HUD reference: user-supplied tighter photograph, Intercontinental belt over shoulder, white paw-print forearm sleeves (IMG_4974.webp). Proposed assignment; use appropriate tighter crop to match stock HUD. Reference supplied in CP519 chat; durable private link not yet recorded.
- Portraits: pending native slot measurement and authentic pixel-art conversion. Prior generated poster/card variants rejected; do not use them as production assets.
- Geometry: standing appearance locked; remaining broader mechanical geometry (contact, reach, depth and paired alignment). Provisional fixture values are not final production calibration.
- Initial match-test direction: reuse established standard mechanics where supported (strikes, clothesline, shoulder block, body slam, standard vertical suplex, pinfall); use standard vertical suplex temporarily while developing delayed vertical suplex; running powerslam signature finisher. These are proposed test moves, not a verified integrated moveset. Preserve Bulldog-specific visual identity; no stock sprite substitution. Genuine animation and paired live tests still outstanding.
- Evidence: docs/cp519/CP519_BULLDOG_RGBA_PROGRESS.md. Next substantive CP519 task remains actual functional wrestler integration, with presentation requirements tracked in parallel.

## 5. CP520 — Randy Savage
User confirms existing Player Select/HUD artwork is already available. Recover and reuse it; do not redesign or regenerate it. Record original links/slot dimensions and verify actual routing when integrating. Retain accepted 41% 2012 source treatment direction; original Savage sprite ZIP, wrestler table and shared animation table hashes now match the recovered CP443 bank (CP519 source recovery). Production artwork and routing still require their own validation. Do not reopen accepted modes or deferred WCW development.

Overall planning estimate unchanged at 75%; this standard records requirements, not new gameplay or portrait completion.

### Mandatory Aseprite continuity (18 December 2026)
Before each sprite-development piece, recover and verify the actual Aseprite executable using docs/cp519/CP519_ASEPRITE_RECOVERY.md. Use editable layers and timelines in authoring, retain .aseprite projects and verify exports. If unavailable, restore it before further sprite authoring; report any blocker explicitly. Do not substitute a PNG-only workflow. CP519 delayed suplex visual draft rejected: missing convincing backward fall and unacceptable sprite quality. Preserve mechanical evidence, await user's Bulldog video reference, then refine using Animal and Golden Master references. No artistic acceptance implied.

### Universal grapple dominance exchange
User requires visible native collar-and-elbow struggle, alternating shoulder push/pull and dominance establishment before applicable grapple execution. Preserve Golden Master input/state-dependent exchange cadence, not a fixed count. Independent wrestler artwork must resolve each native exchange phase; static paired placeholders are not acceptance quality. Use verified Aseprite, preserve approved delayed suplex mechanics, test both facings. CP519 next priority before powerslam: recover native exchange poses and integrate Bulldog-specific exchange artwork and verify full native controller-driven sequence. Apply universally to future wrestlers.
