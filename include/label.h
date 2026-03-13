#ifndef LABEL_H
#define LABEL_H

#include <stddef.h>
#include "element.h"

struct label {
    struct element element;
    char *text;
    size_t text_bytes;
};

#define LABEL_CENTER (1 << 0)

struct label *label_create(struct element *parent, uint32_t flags, const char *text, ptrdiff_t text_bytes);
int label_message(struct element *element, enum message message, int di, void *dp);
void label_set_content(struct label *label, const char *text, ptrdiff_t text_bytes);

#endif
