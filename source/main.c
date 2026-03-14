#include "button.h"
#include "element.h"
#include "label.h"
#include "panel.h"
#include "platform.h"

#include <stdio.h>

struct toolkit toolkit;

int count;
struct label *countlabel;
struct panel *container;
struct panel *row;

struct button *increment_button;
struct button *decrement_button;

int decrement_button_message(struct element *element, enum message message, int di, void *dp);
int increment_button_message(struct element *element, enum message message, int di, void *dp);
void populate();

#ifdef PLATFORM_WIN32
int WinMain(HINSTANCE instance, HINSTANCE previous_instance, LPSTR cmdline, int show_command) {
#else
int main() {
#endif
    count = 5;
    platform_initialize();
    struct window *window = window_create("OpenGL", 400, 120);

    struct panel *panel = panel_create(&window->element, PANEL_GREY);
    panel->border = rectangle_make(10, 10, 10, 10);
    panel->gap = 15;

    container = panel_create(&panel->element, ELEMENT_H_FILL | ELEMENT_V_FILL);
    populate();
    return message_loop();
}

int increment_button_message(struct element *element, enum message message, int di, void *dp) {
    if (message == MESSAGE_BUTTON_GET_COLOR) {
        if (count == 10) {
            *(uint32_t *) dp = 0xCCCCCC;
        } else {
        }
    } else if (message == MESSAGE_CLICKED) {
        if (count < 10) {
            ++count;
            char buffer[64];
            snprintf(buffer, sizeof(buffer), "Count: %d", count);
            label_set_content(countlabel, buffer, -1);
            element_repaint(&increment_button->element, NULL);
            element_repaint(&decrement_button->element, NULL);
            element_repaint(&countlabel->element, NULL);
        }
    }
    return 0;
}

int decrement_button_message(struct element *element, enum message message, int di, void *dp) {
    if (message == MESSAGE_BUTTON_GET_COLOR) {
        if (count == 0) {
            *(uint32_t *) dp = 0xCCCCCC;
        } else {
        }
    } else if (message == MESSAGE_CLICKED) {
        if (count > 0) {
            --count;
            char buffer[64];
            snprintf(buffer, sizeof(buffer), "Count: %d", count);
            label_set_content(countlabel, buffer, -1);
            element_repaint(&increment_button->element, NULL);
            element_repaint(&decrement_button->element, NULL);
            element_repaint(&countlabel->element, NULL);
        }
    }
    return 0;
}

void populate() {
    for (uintptr_t i = 0; i < container->element.child_count; ++i)
        element_destroy(container->element.children[i]);

    {
        row = panel_create(&container->element, PANEL_HORIZONTAL | ELEMENT_H_FILL);

        decrement_button = button_create(&row->element, 0, "-", -1);
        decrement_button->element.user_message_handler = decrement_button_message;

        char buffer[64];
        snprintf(buffer, sizeof(buffer), "Count: %d", count);
        countlabel = label_create(&row->element, ELEMENT_H_FILL | LABEL_CENTER, buffer, -1);

        increment_button = button_create(&row->element, 0, "+", -1);
        increment_button->element.user_message_handler = increment_button_message;
    }

    element_message(&container->element, MESSAGE_LAYOUT, 0, 0);
    element_repaint(&container->element, NULL);
}
