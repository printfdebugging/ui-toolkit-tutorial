#include "panel.h"
#include "element.h"
#include "platform.h"

struct panel *panel_create(struct element *parent, uint32_t flags) {
    return (struct panel *) element_create(sizeof(struct panel), parent, flags, panel_message);
}

int panel_message(struct element *element, enum message message, int di, void *dp) {
    struct panel *panel = (struct panel *) element;
    bool horizontal = element->flags & PANEL_HORIZONTAL;
    if (message == MESSAGE_PAINT) {
        if (element->flags & PANEL_GREY) {
            draw_block((struct painter *) dp, element->bounds, 0xCCCCCC);
        } else if (element->flags & PANEL_WHITE) {
            draw_block((struct painter *) dp, element->bounds, 0xFFFFFF);
        } else {
            /* transparent background */
        }
    } else if (message == MESSAGE_LAYOUT) {
        __panel_layout(panel, element->bounds, false);
        element_repaint(element, NULL);
    } else if (message == MESSAGE_GET_WIDTH) {
        return horizontal ? __panel_layout(panel, rectangle_make(0, 0, 0, di), true) : __panel_measure(panel);
    } else if (message == MESSAGE_GET_HEIGHT) {
        return horizontal ? __panel_measure(panel) : __panel_layout(panel, rectangle_make(0, di, 0, 0), true);
    }

    return 0;
}

int __panel_measure(struct panel *panel) {
    bool horizontal = panel->element.flags & PANEL_HORIZONTAL;
    int size = 0;
    for (uintptr_t i = 0; i < panel->element.child_count; ++i) {
        if (panel->element.children[i]->flags & ELEMENT_DESTROY)
            continue;
        int child_size = element_message(panel->element.children[i], horizontal ? MESSAGE_GET_HEIGHT : MESSAGE_GET_WIDTH, 0, 0);
        if (child_size > size) size = child_size;
    }

    int border = horizontal ? (panel->border.top + panel->border.bottom)  /* row */
                            : (panel->border.left + panel->border.right); /* column */

    return size + border;
}

int __panel_layout(struct panel *panel, struct rectangle bounds, bool measure) {
    bool horizontal = panel->element.flags & PANEL_HORIZONTAL;

    int position = horizontal ? panel->border.left : panel->border.top;
    int other_border = horizontal ? panel->border.top : panel->border.left;
    int hspace = bounds.right - bounds.left - panel->border.left - panel->border.right;
    int vspace = bounds.bottom - bounds.top - panel->border.top - panel->border.bottom;

    int available = horizontal ? hspace : vspace;
    int fill = 0;
    int per_fill = 0;
    int count = 0;

    for (uintptr_t i = 0; i < panel->element.child_count; ++i) {
        if (panel->element.children[i]->flags & ELEMENT_DESTROY)
            continue;
        ++count;
        if (horizontal) {
            if (panel->element.children[i]->flags & ELEMENT_H_FILL) {
                ++fill;
            } else if (available > 0) {
                available -= element_message(panel->element.children[i], MESSAGE_GET_WIDTH, vspace, 0);
            }
        } else {
            if (panel->element.children[i]->flags & ELEMENT_V_FILL) {
                ++fill;
            } else if (available > 0) {
                available -= element_message(panel->element.children[i], MESSAGE_GET_HEIGHT, hspace, 0);
            }
        }
    }

    if (count) available -= (count - 1) * panel->gap;
    if (available > 0 && fill) per_fill = available / fill;

    for (uintptr_t i = 0; i < panel->element.child_count; ++i) {
        struct element *child = panel->element.children[i];
        if (child->flags & ELEMENT_DESTROY)
            continue;
        if (horizontal) {
            int height = (child->flags & ELEMENT_V_FILL) ? vspace : element_message(child, MESSAGE_GET_HEIGHT, (child->flags & ELEMENT_H_FILL) ? per_fill : 0, 0);
            int width = (child->flags & ELEMENT_H_FILL) ? per_fill : element_message(child, MESSAGE_GET_WIDTH, height, 0);
            struct rectangle rectangle = rectangle_make(
                position + bounds.left,
                position + width + bounds.left,
                other_border + (vspace - height) / 2 + bounds.top,
                other_border + (vspace + height) / 2 + bounds.top
            );

            if (!measure) element_move(child, rectangle, false);
            position += width + panel->gap;
        } else {
            int width = (child->flags & ELEMENT_H_FILL) ? hspace : element_message(child, MESSAGE_GET_WIDTH, (child->flags & ELEMENT_V_FILL) ? per_fill : 0, 0);
            int height = (child->flags & ELEMENT_V_FILL) ? per_fill : element_message(child, MESSAGE_GET_HEIGHT, width, 0);

            struct rectangle rectangle = rectangle_make(
                other_border + (hspace - width) / 2 + bounds.left,
                other_border + (hspace + width) / 2 + bounds.left,
                position + bounds.top,
                position + height + bounds.top
            );

            if (!measure) element_move(child, rectangle, false);
            position += height + panel->gap;
        }
    }
    return position - (panel->element.child_count ? panel->gap : 0) + (horizontal ? panel->border.right : panel->border.bottom);
}
