# CP418 — Native move driven 2012 paired animation (opt-in laboratory)

Continuing CP417. The actual 1991 native backbreaker handler (move 0x2C in src/anim.c) performs input-driven grapple, hit, damage (0x10), reactions and release. CP418 only composites original 2012 attacker and recipient sprite poses over that SAME native move state while it is in progress. This is a meaningful animation/state integration, but not independently reconstructed 2012 mechanics.

## Native integration
- In an isolated scratch copy of the CP417 native engine, copy \`wf2012_pair_live.h\` and \`wf2012_pair_live.c\` into \`native/src/\`, which already contains \`wf2012_pair_preview.[ch]\` and the role mask.
- Patch \`src/core.c\`: include \`wf2012_pair_live.h\`; call \`wf2012_pair_live_reset()\` at start of \`eng_init_picks\`; call \`wf2012_pair_live_observe(st)\` after the per-object animation pass and before hit bookkeeping.
- Patch \`src/sprite.c\`: include that header; permit source poses 640..703 with \`WF2012_PAIR_LIVE\` as well as old \`WF2012_PAIR_PREVIEW\`; exempt only source-paired recipients from the 1991 hidden-cell / grap44 hidden-half culls; resolve paired preview pose by real native object indices and compositing against attacker's screen anchor.
- C source implements native-action trigger, recipient validity/source-role checks, range and result guards, phase/count-driven timing adapter (1991 0x2C observed phase lengths), native reaction handoff, once-per-continuous-move latch and Royal Rumble exclusion.
- Run only with \`WF2012_LAB_ENABLE=1 WF2012_PAIR_LIVE=backbreaker\`; when testing semantic move route use CP416 explicit candidate CSV. No lab environment means 100% normal game rendering.

## Genuine local native verification
- Compiled full CP417 native engine with Clang, including original CP417 38 character packages and CP415 individual HUD/selection images.
- Clang -Wall -Wextra -Werror + ASan/UBSan in source-neutral synthetic fixture passed. LLVM IR emitted. Test includes role blank, invalid move, native 1991 recipient reaction, Royal Rumble exclusion and opt-in constraints.
- One genuine scripted match: Jake Roberts (slot 45) versus Mr Perfect (71), source MoveID 13 mapped experimentally to original 1991 move 0x2C. Game diagnostic \`WF2012_LIVE_PAIR begin=35 attacker=45 victim=71 move=0x2c mechanics=native\` occurred ONCE.
- Actual 190-frame match produced **380 identical native character state trace lines** with or without new paired art (incl. HP, damage, reaction, recovery), and final 320×240 frame was byte-identical.
- 19 native 120-frame headless match captures across 38 imported actors: 19/19 pixel-identical to CP417 with feature disabled. 1,200-frame selftest digest \`74c7ed06cbd31352\` unchanged.
- Royal Rumble \`rumble.c\` SHA256 \`eded5b1952d52420d41430f0aa60af96310268a81242e5c3e5a71b1d66930e64\` unchanged.
- 18 real native frame captures form a nearest-neighbour-only animated GIF; no generative images.

## Explicit limits
- Original 2012 frame pacing, attacker/recipient source x offsets, scene pose alignment and animation-state event IDs are not certified. Recipient art may not yet align perfectly. The 1991 backbreaker mechanics and HP handling are inherited, not authentic 2012 combat logic.
- Test uses a user-authorized semantic candidate route gated behind lab controls; no moves have been permanently enabled across the roster.
- Full native executable sanitizer runtime not certified, only focused C ASan/UBSan + full native normal build.
- CP417 and protected Golden Master/CP380 preserved; Royal Rumble not modified. Overall project progress stays 67% until independent original source move gameplay is verified.

Next: derive robust source move-to-animation state transitions, apply independent action dispatch from the 2012 move catalog, reconcile physical sprite anchors and impact timing with source references, certify then generalize via Wrestler Factory.
