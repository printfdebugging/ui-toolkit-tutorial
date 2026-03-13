#ifndef BUTTON_H
#define BUTTON_H

#include <stddef.h>
#include "element.h"

struct button {
    struct element element;
    char *text;
    size_t text_bytes;
};

/* `text`       - label for the button
 * `text_bytes` - -1 indicates a zero terminated string */
struct button *button_create(struct element *parent, uint32_t flags, const char *text, ptrdiff_t text_bytes);
int button_message(struct element *element, enum message message, int di, void *dp);

#endif
