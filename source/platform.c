#include "platform.h"

void update() {
    for (uintptr_t i = 0; i < global.window_count; ++i) {
        struct window *window = global.windows[i];
        if (rectangle_valid(window->update_region)) {
            struct painter painter;
            painter.bits = window->bits;
            painter.width = window->width;
            painter.height = window->height;
            painter.clip = rectangle_intersection(rectangle_make(0, window->width, 0, window->height), window->update_region);
            element_paint(&window->element, &painter);
            window_end_paint(window, &painter);
            window->update_region = rectangle_make(0, 0, 0, 0);
        }
    }
}

int window_message(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    (void) dp;
    if (message == MESSAGE_LAYOUT && element->child_count) {
        element_move(element->children[0], element->bounds, false);
        element_repaint(element, NULL);
    }
    return 0;
}

void draw_block(struct painter *painter, struct rectangle rectangle, uint32_t color) {
    rectangle = rectangle_intersection(painter->clip, rectangle);
    for (int y = rectangle.top; y < rectangle.bottom; ++y) {
        for (int x = rectangle.left; x < rectangle.right; ++x) {
            painter->bits[y * painter->width + x] = color;
        }
    }
}

struct window *__find_window(Window window) {
    for (uintptr_t i = 0; i < global.window_count; ++i) {
        if (global.windows[i]->window == window) {
            return global.windows[i];
        }
    }
    return NULL;
}

#if PLATFORM_LINUX
void platform_initialize() {
    global.display = XOpenDisplay(NULL);
    global.visual = XDefaultVisual(global.display, 0);
    global.window_closed_id = XInternAtom(global.display, "WM_DELETE_WINDOW", 0);
}

struct window *window_create(const char *title, int width, int height) {
    /* this is C my friend. since  struct window has struct element as the first member, this create_element call is legal. */
    struct window *window = (struct window *) element_create(sizeof(struct window), NULL, 0, window_message);
    window->element.window = window;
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

void window_end_paint(struct window *window, struct painter *painter) {
    (void) painter;
    XPutImage(
        global.display,
        window->window,
        DefaultGC(global.display, 0),
        window->image,
        window->update_region.left,
        window->update_region.top,
        window->update_region.left,
        window->update_region.top,
        window->update_region.right - window->update_region.left,
        window->update_region.bottom - window->update_region.top
    );
}

int message_loop() {
    update();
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
                window->bits = (uint32_t *) realloc(window->bits, window->width * window->height * 4);
                window->image->width = window->width;
                window->image->height = window->height;
                window->image->bytes_per_line = window->width * 4;
                window->image->data = (char *) window->bits;
                window->element.bounds = rectangle_make(0, window->width, 0, window->height);
                window->element.clip = rectangle_make(0, window->width, 0, window->height);
                element_message(&window->element, MESSAGE_LAYOUT, 0, 0);
                update();
            }
        }
    }
}
#endif /* ifdef PLATFORM_LINUX */

#ifdef PLATFORM_WINDOWS  // TODO
void platform_initialize() {
}

struct window *window_create(const char *title, int width, int height) {
}

int message_loop() {
}

void window_end_paint(struct window *window, struct painter *painter) {
}
#endif /* ifdef PLATFORM_WINDOWS */
