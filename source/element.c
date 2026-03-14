#include "element.h"
#include "platform.h"

#include <string.h>

struct element *element_create(size_t bytes, struct element *parent, uint32_t flags, message_handler handler) {
    struct element *element = (struct element *) calloc(1, bytes);
    element->flags = flags;
    element->class_message_handler = handler;
    if (parent) {
        element->window = parent->window;
        element->parent = parent;
        parent->child_count++;
        parent->children = realloc(parent->children, sizeof(struct element *) * parent->child_count);
        parent->children[parent->child_count - 1] = element;
    }
    return element;
}

struct element *element_findby_point(struct element *element, int x, int y) {
    for (uintptr_t i = 0; i < element->child_count; ++i)
        if (rectangle_contains(element->children[i]->clip, x, y))
            return element_findby_point(element->children[i], x, y);
    return element;
}

int element_empty_message_handler(struct element *element, enum message message, int di, void *dp) {
    return 0;
}

int element_message(struct element *element, enum message message, int di, void *dp) {
    if (message != MESSAGE_DESTROY && (element->flags & ELEMENT_DESTROY))
        return 0;
    if (element->user_message_handler) {
        int result = element->user_message_handler(element, message, di, dp);
        if (result) return result;
    }

    if (element->class_message_handler)
        return element->class_message_handler(element, message, di, dp);
    return 0;
}

void element_move(struct element *element, struct rectangle bounds, bool always_layout) {
    struct rectangle old_clip = element->clip;
    element->clip = rectangle_intersection(element->parent->clip, bounds);
    if (!rectangle_equals(element->bounds, bounds) || !rectangle_equals(element->clip, old_clip) || always_layout) {
        element->bounds = bounds;
        element_message(element, MESSAGE_LAYOUT, 0, 0);
    }
}

void element_paint(struct element *element, struct painter *painter) {
    struct rectangle clip = rectangle_intersection(element->clip, painter->clip);
    if (!rectangle_valid(clip)) return;

    painter->clip = clip;
    /* these functions should define an api in the header so that
     * we can document which component has what, like in this case,
     * we pass painter for dp.*/
    element_message(element, MESSAGE_PAINT, 0, painter);
    for (uintptr_t i = 0; i < element->child_count; ++i) {
        painter->clip = clip;
        element_paint(element->children[i], painter);
    }
}

void element_repaint(struct element *element, struct rectangle *region) {
    if (!region) region = &element->bounds;
    struct rectangle r = rectangle_intersection(*region, element->clip);
    if (rectangle_valid(r)) {
        if (rectangle_valid(element->window->update_region)) {
            element->window->update_region = rectangle_bounding(element->window->update_region, r);
        } else {
            element->window->update_region = r;
        }
    }
}

void element_destroy(struct element *element) {
    if (element->flags & ELEMENT_DESTROY) {
        return;
    }

    element->flags |= ELEMENT_DESTROY;
    struct element *ancestor = element->parent;
    while (ancestor) {
        ancestor->flags |= ELEMENT_DESTROY_DESCENDENT;
        ancestor = ancestor->parent;
    }

    for (uintptr_t i = 0; i < element->child_count; ++i) {
        element_destroy(element->children[i]);
    }
}

bool __element_destroy_now(struct element *element) {
    if (element->flags & ELEMENT_DESTROY_DESCENDENT) {
        element->flags &= ~ELEMENT_DESTROY_DESCENDENT;
        for (uintptr_t i = 0; i < element->child_count; ++i) {
            if (__element_destroy_now(element->children[i])) {
                memmove(&element->children[i], &element->children[i + 1], sizeof(struct element *) * (element->child_count - i - 1));
                --element->child_count;
                --i;
            }
        }
    }

    if (element->flags & ELEMENT_DESTROY) {
        element_message(element, MESSAGE_DESTROY, 0, 0);
        if (element->window->pressed == element)
            __window_set_pressed(element->window, NULL, 0);
        if (element->window->hovered == element)
            element->window->hovered = &element->window->element;

        free(element->children);
        free(element);
        return true;
    }

    return false;
}
