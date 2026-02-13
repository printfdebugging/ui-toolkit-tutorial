#include "arena.h"

#include <stdlib.h>

struct arena *arena_create(uint64_t size) {
    struct arena *arena = malloc(sizeof(struct arena));
    if (!arena)
        return NULL;

    arena->base = malloc(size);
    if (!arena->base)
        return NULL;

    arena->current  = arena->base;
    arena->capacity = size;
    return arena;
}

void *arena_allocate(uint64_t size) {
    return NULL;
}

void arena_reset(struct arena *arena) {
    arena->current = arena->base;
}

void arena_destroy(struct arena *arena) {
    free(arena->base);
    free(arena);
}
