#ifndef ARENA_H
#define ARENA_H

#include <stdint.h>

typedef struct Arena {
    void *base;
    void *current;
    unsigned int capacity;
} Arena;

Arena *arenaCreate(uint64_t size);
void *arenaAllocate(uint64_t size);
void arenaReset(Arena *arena);
void arenaDestroy(Arena *arena);

#endif
