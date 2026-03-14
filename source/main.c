#include "button.h"
#include "label.h"
#include "panel.h"
#include "platform.h"

struct global_state global;

int main() {
    platform_initialize();

    /* create a window */
    const char *title = "OpenGL";
    int width = 300;
    int height = 400;
    struct window *window = window_create(title, width, height);

    struct panel *panel = panel_create(&window->element, PANEL_GREY | ELEMENT_H_FILL);
    panel->gap = 10;
    panel->border = rectangle_make(10, 10, 10, 10);

    label_create(&panel->element, ELEMENT_H_FILL | LABEL_CENTER, "label", -1);
    button_create(&panel->element, ELEMENT_H_FILL, "Button", -1);
    button_create(&panel->element, ELEMENT_H_FILL, "Button", -1);
    button_create(&panel->element, ELEMENT_H_FILL, "Button", -1);
    button_create(&panel->element, ELEMENT_H_FILL, "Button", -1);
    button_create(&panel->element, ELEMENT_H_FILL, "Button", -1);

    return message_loop();
}
