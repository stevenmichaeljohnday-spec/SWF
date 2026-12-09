# CP347 WarGames dual-ring geometry kernel

Non-proprietary deterministic C geometry module developed against CP345 and CP346 standalone arena geometry. **Not integrated with the native wfengine yet.**

- One logical interior seam representing the two adjacent rope sets; 8-pixel art gap.
- Tag-style voluntary passage between the ropes, independent of any actual tag.
- Directed passage for move-impact categories: clothesline, slam, back body drop.
- 16-frame climb or 20-frame airborne swept transition, 16.16 integer coordinates.
- Enforces mat front/back, cage outer bounds, and prohibits normal movement across seam.
- No ring-out/elimination at internal seam. Ring membership is not team identity.

Run tests:
```sh
cc -std=c11 -Wall -Wextra -Werror wargames/wargames_geometry.c tests/test_wargames_geometry.c -o /tmp/test_wg
/tmp/test_wg
```

Assets, standalone SDL preview, and screenshots are in the separate CP347 downloadable development checkpoint, **not** this public repository. Debug preview actors are placeholders. The integration with real engine sprite frames, existing tag climb animation, move collision/reactions and extended camera map remains pending, as does rendered gameplay verification. Golden Master remains protected.
