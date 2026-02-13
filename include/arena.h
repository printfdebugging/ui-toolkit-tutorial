#ifndef ARENA_H
#define ARENA_H

#include <stdint.h>

struct arena {
    void        *base;
    void        *current;
    unsigned int capacity;
};

struct arena *arena_create(uint64_t size);
void         *arena_allocate(uint64_t size);
void          arena_reset(struct arena *arena);
void          arena_destroy(struct arena *arena);

#endif
