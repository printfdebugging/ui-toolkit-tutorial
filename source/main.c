#include <stdio.h>

#include "helpers.h"
#include "platform.h"

struct global_state global;

int main() {
    platform_initialize();
    window_create("hello_world", 300, 200);
    window_create("another_world", 300, 200);
    return message_loop();
}
