# CP352 — verified paired elimination provenance and Savage donor action stage
9 December 2026, based on CP350 native plus CP351 audio countdown patch.

## Native engineering completed
The private native runtime now includes the portable `swf_rr_throw_source_valid` helper, called by three original grapple release handlers (0x19, 0x24, 0x30) BEFORE the action unlinks the reciprocal partner pointers. A new bridge `eng_throw_out_from(attacker,victim,move,verified)` allows a native Royal Rumble ring exit only after a genuine paired release. Legacy game modes delegate to their original throw-out logic. A rope-side idle wrestler cannot satisfy this source gate.

Headless organic 30,000-frame native run: **24** paired releases with explicit attacker/victim/move evidence, **0** provenance rejections, **6** real outside landings; all **13** scheduled entrants present by frame 24,989 with the CP351 **40-second** clock. No forced recycling, synthetic eliminations, or duplicate-art accelerated fixture. **NOT** a completed winner run; outside landing evidence does not independently verify every elimination.

Clang 17 native build PASS. Pure C helper test passes AddressSanitizer + UndefinedBehaviorSanitizer. Original 1200-frame regression still **74c7ed06cbd31352**. Savage combat identity unchanged and passes.

Native visual evidence: 14 captured frames around the first genuine backdrop ring exit. They show a real physical launch and descent, but **the bottom-right landing remains visibly cropped**. This blocks full animation acceptance; original geometry remains approved and unchanged.

## 2012 donor-to-Sprite-Factory bridge
New private `tools/swf_donor_sequence_stage.py` stages **12 original named Savage action sequences** using actual source frame order and repetitions, references the existing **189 mapped native poses**, and creates a visual action contact sheet plus action JSON manifest. The full donor has **269 named animation sequences**. Asset resolution PASS. This is asset and animation source preparation, NOT independent AI/engine runtime animation routing; Savage art still falls back through Perfect (`clone_of:7`) where not implemented. No commercial art is published to GitHub.

## CP351 countdown
The **5-second** supplied crowd WAV and associated native Royal Rumble 3× event clock and portrait staging have been carried into the consolidated CP352 native archive. Separate reported audio gap under a live audio device is still open and not claimed fixed.

## Next acceptance
- Independent Savage animation routing and paired collision verified in native gameplay.
- Complete organic Royal Rumble ending with a winner, full continuity and no proximity-only elimination.
- Ambient/audio fade assessment based on actual SDL output.
