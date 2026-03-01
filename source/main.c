#include <string.h>
#include <stdio.h>

#include "rectangle.h"
#include "platform.h"

struct global_state global;

struct element *parentelement, *childelement;

int parentelementmessage(struct element *element, enum message message, int di, void *dp) {
    if (message == MESSAGE_PAINT) {
        draw_block((struct painter *) dp, element->bounds, 0xffccff);
    } else if (message == MESSAGE_LAYOUT) {
        fprintf(stderr, "layout parent with bounds (%d->%d;%d->%d)\n", element->bounds.left, element->bounds.right, element->bounds.top, element->bounds.bottom);
        element_move(childelement, rectangle_make(50, 100, 50, 100), false);
    } else if (message == MESSAGE_MOUSE_MOVE) {
        fprintf(stderr, "mouse move over parent at (%d,%d)\n", element->window->cursor_xpos, element->window->cursor_ypos);
    } else if (message == MESSAGE_UPDATE) {
        fprintf(stderr, "update parent %d\n", di);
    }

    return 0;
}

int childelementmessage(struct element *element, enum message message, int di, void *dp) {
    if (message == MESSAGE_PAINT) {
        draw_block((struct painter *) dp, element->bounds, 0x444444);
    } else if (message == MESSAGE_LAYOUT) {
        fprintf(stderr, "layout child with bounds (%d->%d;%d->%d)\n", element->bounds.left, element->bounds.right, element->bounds.top, element->bounds.bottom);
    } else if (message == MESSAGE_MOUSE_MOVE) {
        fprintf(stderr, "mouse move over child at (%d,%d)\n", element->window->cursor_xpos, element->window->cursor_ypos);
    } else if (message == MESSAGE_UPDATE) {
        fprintf(stderr, "update child %d\n", di);
    }

    return 0;
}

int main() {
    platform_initialize();
    struct window *window = window_create("hello, world", 300, 200);
    parentelement = element_create(sizeof(struct element), &window->element, 0, parentelementmessage);
    childelement = element_create(sizeof(struct element), parentelement, 0, childelementmessage);
    return message_loop();
}
