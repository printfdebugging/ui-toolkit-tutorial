#ifndef HELPERS_H
#define HELPERS_H

#include <stdint.h>
#include <stdbool.h>

#include "platform.h"

struct global_state {
    struct window **windows;
    uint64_t window_count;
#ifdef PLATFORM_LINUX
    Display *display;
    Visual *visual;
    Atom window_closed_id;
#endif
};

extern struct global_state global;

struct arena {
    void *base;
    void *current;
    unsigned int capacity;
};

struct rope {
};

struct string {
    char *data;
    int size;
};

struct rectangle {
    int left;
    int right;
    int top;
    int bottom;
};

struct arena *arena_create(uint64_t size);
void *arena_allocate(uint64_t size);
void arena_reset(struct arena *arena);
void arena_destroy(struct arena *arena);

struct rectangle rectangle_make(int left, int right, int top, int bottom);
bool rectangle_valid(struct rectangle rectangle);
struct rectangle rectangle_intersection(struct rectangle first, struct rectangle second);
struct rectangle rectangle_bounding(struct rectangle first, struct rectangle second);
bool rectangle_equals(struct rectangle first, struct rectangle second);
bool rectangle_contains(struct rectangle rectangle, int x, int y);

#endif
