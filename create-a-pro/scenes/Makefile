CC=clang
CFLAGS=-std=c11 -O1 -g -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer
.PHONY: test clean
test: tests/test_scene
	./tests/test_scene
tests/test_scene: scene_timeline.c scene_catalog.c scene_timeline.h scene_catalog.h tests/test_scene.c
	$(CC) $(CFLAGS) scene_timeline.c scene_catalog.c tests/test_scene.c -o $@
clean:
	rm -f tests/test_scene
