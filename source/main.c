#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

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

struct element {
    uint32_t flags;
    uint32_t child_count;
    struct element *parent;
    struct element **children;
    struct window *window;
    void *context;
};

struct window {
    struct element element;
    uint32_t *bits;
    int width;
    int height;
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

struct arena {
    void *base;
    void *current;
    unsigned int capacity;
};

struct rope {
};

struct string {
    char *data;
    int size;
};

struct rectangle {
    int left;
    int right;
    int top;
    int bottom;
};

struct global_state global;

struct element *element_create(size_t bytes, struct element *parent, uint32_t flags);
void platform_initialize();
struct window *window_create(const char *title, int width, int height);
int message_loop();

struct arena *arena_create(uint64_t size);
void *arena_allocate(uint64_t size);
void arena_reset(struct arena *arena);
void arena_destroy(struct arena *arena);

struct rectangle rectangle_make(int left, int right, int top, int bottom);
bool rectangle_valid(struct rectangle rectangle);
struct rectangle rectangle_intersection(struct rectangle first, struct rectangle second);
struct rectangle rectangle_bounding(struct rectangle first, struct rectangle second);
bool rectangle_equals(struct rectangle first, struct rectangle second);
bool rectangle_contains(struct rectangle rectangle, int x, int y);

int main() {
    platform_initialize();
    struct window *window = window_create("hello_world", 300, 200);
    struct element *parent = element_create(sizeof(struct element), &window->element, 0);
    element_create(sizeof(struct element), parent, 0);
    return message_loop();
}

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

#ifdef PLATFORM_WINDOWS /* TODO: https://raw.githubusercontent.com/nakst/cdn/main/part2.c */
void platform_initialize() {
}

struct window *window_create(const char *title, int width, int height) {
}

int message_loop() {
}
#endif /* ifdef PLATFORM_WINDOWS */

struct arena *arena_create(uint64_t size) {
    struct arena *arena = malloc(sizeof(struct arena));
    if (!arena)
        return NULL;

    arena->base = malloc(size);
    if (!arena->base)
        return NULL;

    arena->current = arena->base;
    arena->capacity = size;
    return arena;
}

void *arena_allocate(uint64_t size) {
    return NULL;
}

void arena_reset(struct arena *arena) {
    arena->current = arena->base;
}

void arena_destroy(struct arena *arena) {
    free(arena->base);
    free(arena);
}

struct rectangle rectangle_make(int left, int right, int top, int bottom) {
    return (struct rectangle) {
        .top = top,
        .left = left,
        .bottom = bottom,
        .right = right,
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

struct element *element_create(size_t bytes, struct element *parent, uint32_t flags) {
    struct element *element = (struct element *) calloc(1, bytes);
    element->flags = flags;
    if (parent) {
        element->window = parent->window;
        element->parent = parent;
        parent->child_count++;
        parent->children = realloc(parent->children, sizeof(struct element *) * parent->child_count);
        parent->children[parent->child_count - 1] = element;
    }
    return element;
}
