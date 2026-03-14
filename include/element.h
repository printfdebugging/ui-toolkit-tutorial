#ifndef ELEMENT_H
#define ELEMENT_H

#include <stdint.h>
#include <stdlib.h>

#include "rectangle.h"

struct element;
struct painter;

enum message {
    MESSAGE_LAYOUT,
    MESSAGE_PAINT,
    MESSAGE_MOUSE_MOVE,
    MESSAGE_UPDATE,
    MESSAGE_LEFT_DOWN,
    MESSAGE_LEFT_UP,
    MESSAGE_MIDDLE_DOWN,
    MESSAGE_MIDDLE_UP,
    MESSAGE_RIGHT_DOWN,
    MESSAGE_RIGHT_UP,
    MESSAGE_MOUSE_DRAG,
    MESSAGE_CLICKED,
    MESSAGE_BUTTON_GET_COLOR,
    MESSAGE_GET_HEIGHT, /* di = width */
    MESSAGE_GET_WIDTH,  /* di = 0 */
    MESSAGE_DESTROY,

    MESSAGE_USER,
};

typedef int (*message_handler)(struct element *element, enum message message, int di, void *dp);

#define ELEMENT_DESTROY            (1 << 30)
#define ELEMENT_DESTROY_DESCENDENT (1 << 31)

struct element {
    uint32_t flags;
    uint32_t child_count;
    struct rectangle bounds;
    struct rectangle clip;
    struct element *parent;
    struct element **children;
    struct window *window;
    message_handler class_message_handler;
    message_handler user_message_handler;
    void *context;
};

struct element *element_create(size_t bytes, struct element *parent, uint32_t flags, message_handler handler);
struct element *element_findby_point(struct element *element, int x, int y);
int element_message(struct element *element, enum message message, int di, void *dp);
int element_empty_message_handler(struct element *element, enum message message, int di, void *dp);
void element_move(struct element *element, struct rectangle bounds, bool always_layout);
void element_paint(struct element *element, struct painter *painter);
void element_repaint(struct element *element, struct rectangle *region);
void element_destroy(struct element *element);
bool __element_destroy_now(struct element *element);

#endif
