#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#if defined(__linux__)
#define PLATFORM_LINUX 1
#elif defined(WIN32)
#define PLATFOROM_WIN32 1
#endif  // __linux__

#ifdef PLATFORM_WIN32
#define Rectangle W32Rectangle
#include <windows.h>
#undef Rectangle
#endif

#ifdef PLATFORM_LINUX
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <X11/cursorfont.h>
#endif

struct element;
struct rectangle;

enum message {
    MESSAGE_LAYOUT,
    MESSAGE_PAINT,
    MESSAGE_USER,
};

struct rectangle {
    int left;
    int right;
    int top;
    int bottom;
};

typedef int (*message_handler)(struct element *element, enum message message, int di, void *dp);

struct element {
    uint32_t flags;
    uint32_t child_count;
    struct rectangle bounds;
    struct rectangle clip;
    struct element *parent;
    struct element **children;
    struct window *window;
    message_handler class_message_handler;
    message_handler user_message_handler;
    void *context;
};

struct painter {
    struct rectangle clip;
    uint32_t *bits;
    int width, height;
};

struct window {
    struct element element;
    uint32_t *bits;
    int width;
    int height;
    struct rectangle update_region;
#ifdef PLATFORM_WIN32
    HWND hwnd;
    bool tracking_leave;
#endif
#ifdef PLATFORM_LINUX
    Window window;
    XImage *image;
#endif
};

struct global_state {
    struct window **windows;
    uint64_t window_count;
#ifdef PLATFORM_LINUX
    Display *display;
    Visual *visual;
    Atom window_closed_id;
#endif
};

struct global_state global;

void draw_block(struct painter *painter, struct rectangle rectangle, uint32_t color);

int empty_message_handler(struct element *element, enum message message, int di, void *dp);

struct element *element_create(size_t bytes, struct element *parent, uint32_t flags, message_handler handler);
int element_message(struct element *element, enum message message, int di, void *dp);
void element_move(struct element *element, struct rectangle bounds, bool always_layout);
void element_paint(struct element *element, struct painter *painter);
void element_repaint(struct element *element, struct rectangle *region);

void platform_initialize();

struct window *window_create(const char *title, int width, int height);
void window_end_paint(struct window *window, struct painter *painter);
int window_message(struct element *element, enum message message, int di, void *dp);
int message_loop();
void update();

struct rectangle rectangle_make(int left, int right, int top, int bottom);
bool rectangle_valid(struct rectangle rectangle);
struct rectangle rectangle_intersection(struct rectangle first, struct rectangle second);
struct rectangle rectangle_bounding(struct rectangle first, struct rectangle second);
bool rectangle_equals(struct rectangle first, struct rectangle second);
bool rectangle_contains(struct rectangle rectangle, int x, int y);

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

#ifdef PLATFORM_WINDOWS /* TODO: https://raw.githubusercontent.com/nakst/cdn/main/part2.c */
void platform_initialize() {
}

struct window *window_create(const char *title, int width, int height) {
}

int message_loop() {
}
#endif /* ifdef PLATFORM_WINDOWS */

struct rectangle rectangle_make(int left, int right, int top, int bottom) {
    return (struct rectangle) {
        .left = left,
        .right = right,
        .top = top,
        .bottom = bottom,
    };
}

bool rectangle_valid(struct rectangle rectangle) {
    return rectangle.right - rectangle.left > 0 &&
           rectangle.bottom - rectangle.top > 0;
}

struct rectangle rectangle_intersection(struct rectangle first, struct rectangle second) {
    struct rectangle rectangle = first;
    if (first.top < second.top)
        rectangle.top = second.top;
    if (first.left < second.left)
        rectangle.top = second.left;
    if (first.right > second.right)
        rectangle.right = second.right;
    if (first.bottom > second.bottom)
        rectangle.bottom = second.bottom;

    return rectangle;
}

struct rectangle rectangle_bounding(struct rectangle first, struct rectangle second) {
    struct rectangle rectangle;
    rectangle.top = first.top < second.top ? first.top : second.top;
    rectangle.bottom = first.bottom > second.bottom ? first.bottom : second.bottom;
    rectangle.left = first.left < second.left ? first.left : second.left;
    rectangle.right = first.right > second.right ? first.right : second.right;
    return rectangle;
}

bool rectangle_equals(struct rectangle first, struct rectangle second) {
    if (first.top == second.top && first.left == second.left &&
        first.bottom == second.bottom && first.right == second.right)
        return true;
    return false;
}

bool rectangle_contains(struct rectangle rectangle, int x, int y) {
    if (rectangle.top <= y && y < rectangle.bottom && rectangle.left <= x && x < rectangle.right)
        return true;
    return false;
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

struct element *element_create(size_t bytes, struct element *parent, uint32_t flags, message_handler handler) {
    struct element *element = (struct element *) calloc(1, bytes);
    element->flags = flags;
    element->class_message_handler = handler;
    if (parent) {
        element->window = parent->window;
        element->parent = parent;
        parent->child_count++;
        parent->children = realloc(parent->children, sizeof(struct element *) * parent->child_count);
        parent->children[parent->child_count - 1] = element;
    }
    return element;
}

int empty_message_handler(struct element *element, enum message message, int di, void *dp) {
    return 0;
}

int element_message(struct element *element, enum message message, int di, void *dp) {
    if (element->user_message_handler) {
        int result = element->user_message_handler(element, message, di, dp);
        if (result) return result;
    }

    if (element->class_message_handler)
        return element->class_message_handler(element, message, di, dp);
    return 0;
}

// what does this exactly do?
void element_move(struct element *element, struct rectangle bounds, bool always_layout) {
    struct rectangle old_clip = element->clip;
    element->clip = rectangle_intersection(element->parent->clip, bounds);
    if (!rectangle_equals(element->bounds, bounds) || !rectangle_equals(element->clip, old_clip) || always_layout) {
        element->bounds = bounds;
        element_message(element, MESSAGE_LAYOUT, 0, 0);
    }
}

void element_paint(struct element *element, struct painter *painter) {
    struct rectangle clip = rectangle_intersection(element->clip, painter->clip);
    if (!rectangle_valid(clip)) return;

    painter->clip = clip;
    /* these functions should define an api in the header so that
     * we can document which component has what, like in this case,
     * we pass painter for dp.*/
    element_message(element, MESSAGE_PAINT, 0, painter);
    for (uintptr_t i = 0; i < element->child_count; ++i) {
        painter->clip = clip;
        element_paint(element->children[i], painter);
    }
}

void element_repaint(struct element *element, struct rectangle *region) {
    if (!region) region = &element->bounds;
    struct rectangle r = rectangle_intersection(*region, element->clip);
    if (rectangle_valid(r)) {
        if (rectangle_valid(element->window->update_region)) {
            element->window->update_region = rectangle_bounding(element->window->update_region, r);
        } else {
            element->window->update_region = r;
        }
    }
}

struct element *a, *b, *c, *d;

// TODO: continue from here
// https://raw.githubusercontent.com/nakst/cdn/main/part5.c
// https://nakst.gitlab.io/tutorial/ui-part-5.html
int amessage(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    (void) dp;
    struct rectangle bounds = element->bounds;
    switch (message) {
        case MESSAGE_LAYOUT:
            fprintf(stderr, "layout 'a' with bounds (%d->%d;%d->%d)\n", bounds.left, bounds.right, bounds.top, bounds.bottom);
            element_move(b, rectangle_make(bounds.left + 20, bounds.right - 20, bounds.top + 20, bounds.bottom - 20), false);
            break;
        case MESSAGE_PAINT:
            draw_block((struct painter *) dp, bounds, 0xFF77FF);
            break;
        case MESSAGE_USER:
            break;
    }
    return 0;
}

int bmessage(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    (void) dp;
    struct rectangle bounds = element->bounds;
    switch (message) {
        case MESSAGE_LAYOUT:
            fprintf(stderr, "layout 'b' with bounds (%d->%d;%d->%d)\n", bounds.left, bounds.right, bounds.top, bounds.bottom);
            element_move(c, rectangle_make(bounds.left + 40, bounds.right - 40, bounds.top + 40, bounds.bottom - 40), false);
            element_move(d, rectangle_make(bounds.right + 40, bounds.right - 40, bounds.top + 40, bounds.bottom - 40), false);
            break;
        case MESSAGE_PAINT:
            draw_block((struct painter *) dp, bounds, 0xDDDDE0);
            break;
        case MESSAGE_USER:
            break;
    }
    return 0;
}

int cmessage(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    (void) dp;

    struct rectangle bounds = element->bounds;
    struct rectangle clip = element->clip;

    switch (message) {
        case MESSAGE_LAYOUT:
            fprintf(stderr, "layout 'c' with bounds (%d->%d;%d->%d)\n", bounds.left, bounds.right, bounds.top, bounds.bottom);
            break;
        case MESSAGE_PAINT:
            draw_block((struct painter *) dp, bounds, 0x33CC33);
            break;
        case MESSAGE_USER:
            break;
    }
    return 0;
}

int dmessage(struct element *element, enum message message, int di, void *dp) {
    (void) di;
    (void) dp;
    struct rectangle bounds = element->bounds;
    struct rectangle clip = element->clip;
    switch (message) {
        case MESSAGE_LAYOUT:
            fprintf(stderr, "layout 'd' with bounds (%d->%d;%d->%d)\n", bounds.left, bounds.right, bounds.top, bounds.bottom);
            break;
        case MESSAGE_PAINT:
            draw_block((struct painter *) dp, bounds, 0x3377FF);
            break;
        case MESSAGE_USER:
            break;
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

int main() {
    platform_initialize();
    struct window *window = window_create("hello_world", 300, 200);
    a = element_create(sizeof(struct element), &window->element, 0, amessage);
    b = element_create(sizeof(struct element), a, 0, bmessage);
    c = element_create(sizeof(struct element), b, 0, cmessage);
    d = element_create(sizeof(struct element), b, 0, dmessage);
    return message_loop();
}
