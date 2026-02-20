#include <X11/Xlib.h>
#include <stdint.h>
#include <stdlib.h>

#include "platform.h"
#include "helpers.h"

/* https://raw.githubusercontent.com/nakst/cdn/main/part2.c */

#if PLATFORM_LINUX
struct window *__find_window(Window window) {
    for (uintptr_t i = 0; i < global.window_count; ++i) {
        if (global.windows[i]->window == window) {
            return global.windows[i];
        }
    }
    return NULL;
}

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
    window->window = XCreateWindow(global.display, DefaultRootWindow(global.display), 0, 0, width, height, 0, 0, InputOutput, CopyFromParent, CWOverrideRedirect, &attributes);
    XStoreName(global.display, window->window, title);
    XSelectInput(global.display, window->window, SubstructureNotifyMask | SubstructureNotifyMask | ExposureMask | PointerMotionMask | ButtonPressMask | ButtonReleaseMask | KeyPressMask | KeyReleaseMask | StructureNotifyMask | EnterWindowMask | LeaveWindowMask | ButtonMotionMask | KeymapStateMask | FocusChangeMask | PropertyChangeMask);
    XMapRaised(global.display, window->window);
    XSetWMProtocols(global.display, window->window, &global.window_closed_id, 1);
    window->image = XCreateImage(global.display, global.visual, 24, ZPixmap, 0, NULL, 10, 10, 32, 0);
    return window;
}

int message_loop() {
    while (true) {
        XEvent event;
        XNextEvent(global.display, &event);
        if (event.type == ClientMessage && (Atom) event.xclient.data.l[0] == global.window_closed_id) {
            return 0;
        } else if (event.type == ConfigureNotify) {
            struct window *window = __find_window(event.xconfigure.window);
            if (!window) continue;

            if (window->width != event.xconfigure.width || window->height != event.xconfigure.height) {
                window->width = event.xconfigure.width;
                window->height = event.xconfigure.height;
                window->image->width = window->width;
                window->image->height = window->height;
                window->image->bytes_per_line = window->width * 4;
                window->image->data = (char *) window->bits;
            }
        }
    }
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
