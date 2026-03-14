#ifndef PANEL_H
#define PANEL_H

#include "element.h"

#define PANEL_HORIZONTAL (1 << 0)
#define PANEL_GREY       (1 << 1)
#define PANEL_WHITE      (1 << 2)

#define ELEMENT_V_FILL (1 << 16)
#define ELEMENT_H_FILL (1 << 17)

struct panel {
    struct element element;
    struct rectangle border;
    int gap;
};

struct panel *panel_create(struct element *parent, uint32_t flags);
int panel_message(struct element *element, enum message message, int di, void *dp);
int __panel_measure(struct panel *panel);
int __panel_layout(struct panel *panel, struct rectangle bounds, bool measure);

#endif
