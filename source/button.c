#include "button.h"
#include "platform.h"

struct button *button_create(struct element *parent, uint32_t flags, const char *text, ptrdiff_t text_bytes) {
    struct button *button = (struct button *) element_create(sizeof(struct button), parent, flags, button_message);
    string_copy(&button->text, &button->text_bytes, text, text_bytes);
    return button;
}

int button_message(struct element *element, enum message message, int di, void *dp) {
    struct button *button = (struct button *) element;
    if (message == MESSAGE_PAINT) {
        struct painter *painter = (struct painter *) dp;
        bool pressed = element->window->pressed == element && element->window->hovered == element;
        uint32_t c = 0xffffff;
        element_message(element, MESSAGE_BUTTON_GET_COLOR, 0, &c);
        uint32_t c1 = pressed ? 0xffffff : 0x000000, c2 = pressed ? 0x000000 : c;
        draw_rectangle(painter, element->bounds, c2, c1);
        draw_string(painter, element->bounds, button->text, button->text_bytes, c1, true);
    } else if (message == MESSAGE_UPDATE) {
        element_repaint(element, NULL);
    } else if (message == MESSAGE_GET_HEIGHT) {
        return 25;
    } else if (message == MESSAGE_GET_WIDTH) {
        return 30 + GLYPH_WIDTH * button->text_bytes;
    } else if (message == MESSAGE_DESTROY) {
        free(button->text);
    }
    return 0;
}
