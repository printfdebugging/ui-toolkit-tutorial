#ifndef PLATFORM_H
#define PLATFORM_H

#if defined(__linux__)
#define PLATFORM_LINUX 1
#elif defined(WIN32)
#define PLATFOROM_WIN32 1
#endif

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

#include <stdint.h>
#include "element.h"

struct painter {
    struct rectangle clip;
    uint32_t *bits;
    int width, height;
};

struct window {
    struct element element;
    struct element *hovered;
    struct element *pressed;
    uint32_t *bits;
    int width;
    int height;
    int cursor_xpos;
    int cursor_ypos;
    int pressed_button;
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

#define GLYPH_WIDTH  (9)
#define GLYPH_HEIGHT (16)

extern struct global_state global;

struct window *window_create(const char *title, int width, int height);

void platform_initialize();
void update();
void draw_block(struct painter *painter, struct rectangle rectangle, uint32_t color);
void draw_rectangle(struct painter *painter, struct rectangle r, uint32_t color, uint32_t border_color);
void draw_string(struct painter *painter, struct rectangle bounds, const char *string, size_t bytes, uint32_t color, bool center_align);
void window_end_paint(struct window *window, struct painter *painter);
void window_input_event(struct window *window, enum message message, int di, void *dp);

/* `element` - is null if the mouse button is not being pressed
 * `button`  - the button that went up or down. */
void __window_set_pressed(struct window *window, struct element *element, int button);

void string_copy(char **destination, size_t *destination_bytes, const char *source, ptrdiff_t source_bytes);

int window_message(struct element *element, enum message message, int di, void *dp);
int message_loop();

#endif
