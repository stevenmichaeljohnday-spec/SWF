#ifndef SWF500_SCENE_H
#define SWF500_SCENE_H
#include <stdint.h>
#include <stddef.h>

/* A separate, strictly opt-in native scene backend. No Golden Master writes.
 * Coordinates in original 1680x720 donor room pixel space.  Higher depth
 * draws first; actors sort within that same depth system. The donor's live
 * visibility/draw events are not inferred from frame-zero source records. */

typedef struct swf500_scene swf500_scene;
typedef struct {
    uint32_t id;
    int32_t x, y, depth;
    uint32_t width, height;
    const uint8_t *rgba;
    uint8_t visible;
} swf500_actor;

typedef struct {
    swf500_scene *active;
    swf500_scene *staged;
    int enabled;
    uint64_t generation;
} swf500_runtime;

/* Error: -1 rejected, 0 ignored (feature disabled), 1 success. */
int swf500_scene_load(const char *path, swf500_scene **scene);
void swf500_scene_free(swf500_scene *scene);
uint32_t swf500_scene_width(const swf500_scene *scene);
uint32_t swf500_scene_height(const swf500_scene *scene);
uint32_t swf500_scene_layers(const swf500_scene *scene);
void swf500_runtime_init(swf500_runtime *runtime);
void swf500_runtime_clear(swf500_runtime *runtime);
void swf500_runtime_enable(swf500_runtime *runtime, int enabled);
int swf500_runtime_stage(swf500_runtime *runtime, const char *path);
int swf500_runtime_commit(swf500_runtime *runtime);
void swf500_runtime_abort(swf500_runtime *runtime);
int swf500_runtime_render(const swf500_runtime *runtime, const swf500_actor *actors,
                          size_t count, uint8_t *rgba, size_t rgba_bytes);
#endif
