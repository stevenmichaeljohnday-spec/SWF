# CP375 native engine patch mirror

The complete, buildable CP375 native source and prebuilt engine are delivered in the CP375 ZIP checkpoint. This GitHub directory mirrors the new source/policy changes; it is **not** the complete engine repository.

## Changes from CP374

1. Replace the monolithic Makefile `wfengine` compiler recipe (122 C translation units in one Clang invocation) with object/depfile compilation (see below).
2. Replace `src/swf_arcade_finale.c` and `.h` with the adjacent source files.
3. In `src/swf_arcade_preview.c` inside `tick()` replace the CP374 champion-card announcement condition with:

```c
int finale_winner=-1;
if(!finale_card_announced &&
   swf_arcade_finale_card_event(completed,
       completed?swf_tournament_champion(&run.bracket,&finale_winner):0,
       finale_frame,st->frame)){
```

4. Extend `development/CP374_Arcade_Finale/tests/test_finale.c` with winner-state (-1/0/1) and INT64_MAX boundary checks.

## Incremental Makefile recipe

Replace original SRC/wfengine section with:

```make
SRC := $(wildcard src/*.c) $(wildcard src/vendor/*.c) $(wildcard tools/*.c)
OBJDIR := .swf-obj
OBJ := $(addprefix $(OBJDIR)/,$(SRC:.c=.o))
DEP := $(OBJ:.o=.d)
CPPFLAGS += $(SDL_CFLAGS) -Isrc
$(OBJDIR)/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(DEFS) -MMD -MP -c $< -o $@
wfengine: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) -lm -lpng $(SDL_LIBS)
-include $(DEP)
```

Add a compiler/flag cache-key prerequisite to the object rule, so changing CC or CFLAGS also rebuilds objects:

```make
.PHONY: swf-compile-config-force
$(OBJDIR)/compile-config: swf-compile-config-force
	@mkdir -p $(OBJDIR)
	@printf '%s\n' '$(CC) $(CPPFLAGS) $(CFLAGS) $(DEFS)' > $@.tmp
	@if cmp -s $@.tmp $@; then rm -f $@.tmp; else mv -f $@.tmp $@; fi
```

Update the object recipe to `$(OBJDIR)/%.o: %.c Makefile $(OBJDIR)/compile-config`. In Makefile's `clean` target additionally include `rm -rf $(OBJDIR)`.

## Verification executed

- Clang 17: all 122 source files compiled and linked.
- LLVM ASan/UBSan: CP374, CP373, CP372, CP365, CP366 and Arcade/Exhibition/WarGames regression tests passed.
- Two real native CPU championship runs: IC Akeem and WrestleMania IV Hogan. Completed bracket at terminal +50 and approved winning art at +210, exact switch at +180.
- Three simulated human-port native tournament paths passed.
- Built engine and protected Golden Master both report stock 1200-frame digest `74c7ed06cbd31352`.
- Still open: sound/cinematics, physical pad, final bracket artwork, Sprite Factory and unresolved final-vacancy policy.

Do not claim a finished no-champion policy: the change only stops a misleading winner-card announcement.
