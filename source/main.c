#include <stdio.h>
#include <string.h>

#include "rectangle.h"
#include "platform.h"

struct global_state global;

int element_msg(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    switch (message) {
        case MESSAGE_LAYOUT: {
        } break;
        case MESSAGE_PAINT: {
            draw_block((struct painter *) dp, element->bounds, 0xFFCCFF);
            for (int i = 0; i < 5; i++)
                for (int j = 0; j < 5; j++)
                    draw_rectangle((struct painter *) dp, rectangle_make(20 + j * 30, 40 + j * 30, 20 + i * 30, 40 + i * 30), 0xFFFFFF, 0x000000);

            const char *message = "Hello, world!";

            for (int i = -2; i <= 2; i++) {
                for (int j = -2; j <= 2; j++) {
                    struct rectangle rectangle = rectangle_make(element->bounds.left - j, element->bounds.right - j, element->bounds.top - i, element->bounds.bottom - i);
                    draw_string((struct painter *) dp, rectangle, message, strlen(message), 0xffffff, true);
                }
            }

            draw_string((struct painter *) dp, element->bounds, message, strlen(message), 0x000000, true);

        } break;
        case MESSAGE_USER: {
        } break;
    }
}

int main() {
    platform_initialize();
    struct window *window = window_create("Hello, World", 640, 480);
    element_create(sizeof(struct element), &window->element, 0, element_msg);
    return message_loop();
}
