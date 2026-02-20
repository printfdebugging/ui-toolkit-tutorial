#include "helpers.h"

#include <stdlib.h>

struct arena *arena_create(uint64_t size) {
    struct arena *arena = malloc(sizeof(struct arena));
    if (!arena)
        return NULL;

    arena->base = malloc(size);
    if (!arena->base)
        return NULL;

    arena->current = arena->base;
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

struct rectangle rectangle_make(int left, int right, int top, int bottom) {
    return (struct rectangle) {
        .top = top,
        .left = left,
        .bottom = bottom,
        .right = right,
    };
}

bool rectangle_valid(struct rectangle rectangle) {
    return rectangle.right - rectangle.left > 0 &&
           rectangle.bottom - rectangle.top > 0;
}

struct rectangle rectangle_intersection(struct rectangle first, struct rectangle second) {
    struct rectangle rectangle = first;
    if (first.top < second.top)
        rectangle.top = second.top;
    if (first.left < second.left)
        rectangle.top = second.left;
    if (first.right > second.right)
        rectangle.right = second.right;
    if (first.bottom > second.bottom)
        rectangle.bottom = second.bottom;

    return rectangle;
}

struct rectangle rectangle_bounding(struct rectangle first, struct rectangle second) {
    struct rectangle rectangle;
    rectangle.top = first.top < second.top ? first.top : second.top;
    rectangle.bottom = first.bottom > second.bottom ? first.bottom : second.bottom;
    rectangle.left = first.left < second.left ? first.left : second.left;
    rectangle.right = first.right > second.right ? first.right : second.right;
    return rectangle;
}

bool rectangle_equals(struct rectangle first, struct rectangle second) {
    if (first.top == second.top && first.left == second.left &&
        first.bottom == second.bottom && first.right == second.right)
        return true;
    return false;
}

bool rectangle_contains(struct rectangle rectangle, int x, int y) {
    if (rectangle.top <= y && y < rectangle.bottom && rectangle.left <= x && x < rectangle.right)
        return true;
    return false;
}
