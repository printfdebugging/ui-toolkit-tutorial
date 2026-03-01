#include <stdio.h>

#include "rectangle.h"
#include "platform.h"

struct global_state global;

struct element *a, *b, *c, *d;

// TODO: continue from here
// https://raw.githubusercontent.com/nakst/cdn/main/part5.c
// https://nakst.gitlab.io/tutorial/ui-part-5.html
int amessage(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    (void) dp;
    struct rectangle bounds = element->bounds;
    switch (message) {
        case MESSAGE_LAYOUT:
            fprintf(stderr, "layout 'a' with bounds (%d->%d;%d->%d)\n", bounds.left, bounds.right, bounds.top, bounds.bottom);
            element_move(b, rectangle_make(bounds.left + 20, bounds.right - 20, bounds.top + 20, bounds.bottom - 20), false);
            break;
        case MESSAGE_PAINT:
            draw_block((struct painter *) dp, bounds, 0xFF77FF);
            break;
        case MESSAGE_USER:
            break;
    }
    return 0;
}

int bmessage(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    (void) dp;
    struct rectangle bounds = element->bounds;
    switch (message) {
        case MESSAGE_LAYOUT:
            fprintf(stderr, "layout 'b' with bounds (%d->%d;%d->%d)\n", bounds.left, bounds.right, bounds.top, bounds.bottom);
            element_move(c, rectangle_make(bounds.left + 40, bounds.right - 40, bounds.top + 40, bounds.bottom - 40), false);
            element_move(d, rectangle_make(bounds.right + 40, bounds.right - 40, bounds.top + 40, bounds.bottom - 40), false);
            break;
        case MESSAGE_PAINT:
            draw_block((struct painter *) dp, bounds, 0xDDDDE0);
            break;
        case MESSAGE_USER:
            break;
    }
    return 0;
}

int cmessage(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    (void) dp;

    struct rectangle bounds = element->bounds;
    struct rectangle clip = element->clip;

    switch (message) {
        case MESSAGE_LAYOUT:
            fprintf(stderr, "layout 'c' with bounds (%d->%d;%d->%d)\n", bounds.left, bounds.right, bounds.top, bounds.bottom);
            break;
        case MESSAGE_PAINT:
            draw_block((struct painter *) dp, bounds, 0x33CC33);
            break;
        case MESSAGE_USER:
            break;
    }
    return 0;
}

int dmessage(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    (void) dp;
    struct rectangle bounds = element->bounds;
    struct rectangle clip = element->clip;
    switch (message) {
        case MESSAGE_LAYOUT:
            fprintf(stderr, "layout 'd' with bounds (%d->%d;%d->%d)\n", bounds.left, bounds.right, bounds.top, bounds.bottom);
            break;
        case MESSAGE_PAINT:
            draw_block((struct painter *) dp, bounds, 0x3377FF);
            break;
        case MESSAGE_USER:
            break;
    }
    return 0;
}

int main() {
    platform_initialize();
    struct window *window = window_create("hello_world", 300, 200);
    a = element_create(sizeof(struct element), &window->element, 0, amessage);
    b = element_create(sizeof(struct element), a, 0, bmessage);
    c = element_create(sizeof(struct element), b, 0, cmessage);
    d = element_create(sizeof(struct element), b, 0, dmessage);
    return message_loop();
}
