#include "arena.h"

#include <stdlib.h>

Arena *arenaCreate(uint64_t size) {
    Arena *arena = malloc(sizeof(struct Arena));
    if (!arena)
        return NULL;

    arena->base = malloc(size);
    if (!arena->base)
        return NULL;

    arena->current = arena->base;
    arena->capacity = size;
    return arena;
}

void *arenaAllocate(uint64_t size) {
    return NULL;
}

void arenaReset(Arena *arena) {
    arena->current = arena->base;
}

void arenaDestroy(Arena *arena) {
    free(arena->base);
    free(arena);
}
