#include <string.h>
#include <stdio.h>

#include "button.h"
#include "label.h"
#include "platform.h"

struct global_state global;

struct button *button;
struct label *label;
int counter = 0;

void update_label() {
    char buffer[50];
    snprintf(buffer, sizeof(buffer), "click count: %d", counter);
    label_set_content(label, buffer, -1);
    element_repaint(&label->element, NULL);
}

int custom_button_message(struct element *element, enum message message, int di, void *dp) {
    if (message == MESSAGE_CLICKED) {
        ++counter;
        update_label();
    }

    return 0;
}

int layout_element_message(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    if (message == MESSAGE_LAYOUT) {
        element_move(&button->element, rectangle_make(10, 200, 10, 40), false);
        element_move(&label->element, rectangle_make(10, element->bounds.right - 10, 50, 90), false);
    } else if (message == MESSAGE_PAINT) {
        draw_block((struct painter *) dp, element->bounds, 0xFFCCFF);
    }
    return 0;
}

int main() {
    platform_initialize();
    struct window *window = window_create("hello, world", 300, 200);
    struct element *element = element_create(sizeof(struct element), &window->element, 0, layout_element_message);
    button = button_create(element, 0, "increment counter", -1);
    button->element.user_message_handler = custom_button_message;
    label = label_create(element, LABEL_CENTER, NULL, 0);

    update_label();

    return message_loop();
}
