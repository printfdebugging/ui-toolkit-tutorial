#include "label.h"
#include "platform.h"

struct label *label_create(struct element *parent, uint32_t flags, const char *text, ptrdiff_t text_bytes) {
    struct label *label = (struct label *) element_create(sizeof(struct label), parent, flags, label_message);
    string_copy(&label->text, &label->text_bytes, text, text_bytes);
    return label;
}

int label_message(struct element *element, enum message message, int di, void *dp) {
    struct label *label = (struct label *) element;
    if (message == MESSAGE_PAINT) {
        draw_string((struct painter *) dp, element->bounds, label->text, label->text_bytes, 0x000000, element->flags & LABEL_CENTER);
    } else if (message == MESSAGE_GET_HEIGHT) {
        return GLYPH_HEIGHT;
    } else if (message == MESSAGE_GET_WIDTH) {
        return GLYPH_WIDTH * label->text_bytes;
    } else if (message == MESSAGE_DESTROY) {
        free(label->text);
    }
    return 0;
}

void label_set_content(struct label *label, const char *text, ptrdiff_t text_bytes) {
    string_copy(&label->text, &label->text_bytes, text, text_bytes);
}
