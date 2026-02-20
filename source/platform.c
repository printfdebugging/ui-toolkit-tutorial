#include <X11/Xlib.h>
#include <stdlib.h>

#include "platform.h"
#include "helpers.h"

/* https://raw.githubusercontent.com/nakst/cdn/main/part2.c */

#if PLATFORM_LINUX
void platform_initialize() {
    global.display = XOpenDisplay(NULL);
    global.visual = XDefaultVisual(global.display, 0);
    global.window_closed_id = XInternAtom(global.display, "WM_DELETE_WINDOW", 0);
}

struct window *window_create(const char *title, int width, int height) {
    struct window *window = (struct window *) calloc(1, sizeof(struct window));
    global.window_count++;
    global.windows = realloc(global.windows, sizeof(struct window *) * global.window_count);
    global.windows[global.window_count - 1] = window;

    XSetWindowAttributes attributes = {};
    window->window = XCreateWindow(...);

    return window;
}

int message_loop() {
}
#endif /* ifdef PLATFORM_LINUX */

#ifdef PLATFORM_WINDOWS
void platform_initialize() {
}

struct window *window_create(const char *title, int width, int height) {
}

int message_loop() {
}
#endif /* ifdef PLATFORM_WINDOWS */
