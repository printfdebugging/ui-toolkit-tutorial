#include <string.h>
#include <stdio.h>

#include "platform.h"
#include "element.h"
#include "rectangle.h"

struct toolkit {
    struct window **windows;
    uint64_t window_count;
#ifdef PLATFORM_LINUX
    Display *display;
    Visual *visual;
    Atom window_closed_id;
#endif
};

static struct toolkit toolkit;

void update() {
    for (uintptr_t i = 0; i < toolkit.window_count; ++i) {
        struct window *window = toolkit.windows[i];
        if (__element_destroy_now(&window->element)) {
            toolkit.windows[i] = toolkit.windows[toolkit.window_count - 1];
            --toolkit.window_count;
            --i;
        } else if (rectangle_valid(window->update_region)) {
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

/* check this one */
void draw_rectangle(struct painter *painter, struct rectangle r, uint32_t color, uint32_t border_color) {
    struct rectangle clip = rectangle_intersection(painter->clip, r);
    struct rectangle oldclip = painter->clip;
    if (!rectangle_valid(r)) return;
    painter->clip = clip;

    draw_block(painter, clip, color);
    draw_block(painter, rectangle_make(clip.left, clip.left + 1, clip.top, clip.bottom), border_color);
    draw_block(painter, rectangle_make(clip.right - 1, clip.right, clip.top, clip.bottom), border_color);
    draw_block(painter, rectangle_make(clip.left, clip.right, clip.top, clip.top + 1), border_color);
    draw_block(painter, rectangle_make(clip.left, clip.right, clip.bottom - 1, clip.bottom), border_color);
    painter->clip = oldclip;
}

/* clang-format off */
const uint64_t font[] = {
	0x0000000000000000UL, 0x0000000000000000UL, 0xBD8181A5817E0000UL, 0x000000007E818199UL, 0xC3FFFFDBFF7E0000UL, 0x000000007EFFFFE7UL, 0x7F7F7F3600000000UL, 0x00000000081C3E7FUL, 
	0x7F3E1C0800000000UL, 0x0000000000081C3EUL, 0xE7E73C3C18000000UL, 0x000000003C1818E7UL, 0xFFFF7E3C18000000UL, 0x000000003C18187EUL, 0x3C18000000000000UL, 0x000000000000183CUL, 
	0xC3E7FFFFFFFFFFFFUL, 0xFFFFFFFFFFFFE7C3UL, 0x42663C0000000000UL, 0x00000000003C6642UL, 0xBD99C3FFFFFFFFFFUL, 0xFFFFFFFFFFC399BDUL, 0x331E4C5870780000UL, 0x000000001E333333UL, 
	0x3C666666663C0000UL, 0x0000000018187E18UL, 0x0C0C0CFCCCFC0000UL, 0x00000000070F0E0CUL, 0xC6C6C6FEC6FE0000UL, 0x0000000367E7E6C6UL, 0xE73CDB1818000000UL, 0x000000001818DB3CUL, 
	0x1F7F1F0F07030100UL, 0x000000000103070FUL, 0x7C7F7C7870604000UL, 0x0000000040607078UL, 0x1818187E3C180000UL, 0x0000000000183C7EUL, 0x6666666666660000UL, 0x0000000066660066UL, 
	0xD8DEDBDBDBFE0000UL, 0x00000000D8D8D8D8UL, 0x6363361C06633E00UL, 0x0000003E63301C36UL, 0x0000000000000000UL, 0x000000007F7F7F7FUL, 0x1818187E3C180000UL, 0x000000007E183C7EUL, 
	0x1818187E3C180000UL, 0x0000000018181818UL, 0x1818181818180000UL, 0x00000000183C7E18UL, 0x7F30180000000000UL, 0x0000000000001830UL, 0x7F060C0000000000UL, 0x0000000000000C06UL, 
	0x0303000000000000UL, 0x0000000000007F03UL, 0xFF66240000000000UL, 0x0000000000002466UL, 0x3E1C1C0800000000UL, 0x00000000007F7F3EUL, 0x3E3E7F7F00000000UL, 0x0000000000081C1CUL, 
	0x0000000000000000UL, 0x0000000000000000UL, 0x18183C3C3C180000UL, 0x0000000018180018UL, 0x0000002466666600UL, 0x0000000000000000UL, 0x36367F3636000000UL, 0x0000000036367F36UL, 
	0x603E0343633E1818UL, 0x000018183E636160UL, 0x1830634300000000UL, 0x000000006163060CUL, 0x3B6E1C36361C0000UL, 0x000000006E333333UL, 0x000000060C0C0C00UL, 0x0000000000000000UL, 
	0x0C0C0C0C18300000UL, 0x0000000030180C0CUL, 0x30303030180C0000UL, 0x000000000C183030UL, 0xFF3C660000000000UL, 0x000000000000663CUL, 0x7E18180000000000UL, 0x0000000000001818UL, 
	0x0000000000000000UL, 0x0000000C18181800UL, 0x7F00000000000000UL, 0x0000000000000000UL, 0x0000000000000000UL, 0x0000000018180000UL, 0x1830604000000000UL, 0x000000000103060CUL, 
	0xDBDBC3C3663C0000UL, 0x000000003C66C3C3UL, 0x1818181E1C180000UL, 0x000000007E181818UL, 0x0C183060633E0000UL, 0x000000007F630306UL, 0x603C6060633E0000UL, 0x000000003E636060UL, 
	0x7F33363C38300000UL, 0x0000000078303030UL, 0x603F0303037F0000UL, 0x000000003E636060UL, 0x633F0303061C0000UL, 0x000000003E636363UL, 0x18306060637F0000UL, 0x000000000C0C0C0CUL, 
	0x633E6363633E0000UL, 0x000000003E636363UL, 0x607E6363633E0000UL, 0x000000001E306060UL, 0x0000181800000000UL, 0x0000000000181800UL, 0x0000181800000000UL, 0x000000000C181800UL, 
	0x060C183060000000UL, 0x000000006030180CUL, 0x00007E0000000000UL, 0x000000000000007EUL, 0x6030180C06000000UL, 0x00000000060C1830UL, 0x18183063633E0000UL, 0x0000000018180018UL, 
	0x7B7B63633E000000UL, 0x000000003E033B7BUL, 0x7F6363361C080000UL, 0x0000000063636363UL, 0x663E6666663F0000UL, 0x000000003F666666UL, 0x03030343663C0000UL, 0x000000003C664303UL, 
	0x66666666361F0000UL, 0x000000001F366666UL, 0x161E1646667F0000UL, 0x000000007F664606UL, 0x161E1646667F0000UL, 0x000000000F060606UL, 0x7B030343663C0000UL, 0x000000005C666363UL, 
	0x637F636363630000UL, 0x0000000063636363UL, 0x18181818183C0000UL, 0x000000003C181818UL, 0x3030303030780000UL, 0x000000001E333333UL, 0x1E1E366666670000UL, 0x0000000067666636UL, 
	0x06060606060F0000UL, 0x000000007F664606UL, 0xC3DBFFFFE7C30000UL, 0x00000000C3C3C3C3UL, 0x737B7F6F67630000UL, 0x0000000063636363UL, 0x63636363633E0000UL, 0x000000003E636363UL, 
	0x063E6666663F0000UL, 0x000000000F060606UL, 0x63636363633E0000UL, 0x000070303E7B6B63UL, 0x363E6666663F0000UL, 0x0000000067666666UL, 0x301C0663633E0000UL, 0x000000003E636360UL, 
	0x18181899DBFF0000UL, 0x000000003C181818UL, 0x6363636363630000UL, 0x000000003E636363UL, 0xC3C3C3C3C3C30000UL, 0x00000000183C66C3UL, 0xDBC3C3C3C3C30000UL, 0x000000006666FFDBUL, 
	0x18183C66C3C30000UL, 0x00000000C3C3663CUL, 0x183C66C3C3C30000UL, 0x000000003C181818UL, 0x0C183061C3FF0000UL, 0x00000000FFC38306UL, 0x0C0C0C0C0C3C0000UL, 0x000000003C0C0C0CUL, 
	0x1C0E070301000000UL, 0x0000000040607038UL, 0x30303030303C0000UL, 0x000000003C303030UL, 0x0000000063361C08UL, 0x0000000000000000UL, 0x0000000000000000UL, 0x0000FF0000000000UL, 
	0x0000000000180C0CUL, 0x0000000000000000UL, 0x3E301E0000000000UL, 0x000000006E333333UL, 0x66361E0606070000UL, 0x000000003E666666UL, 0x03633E0000000000UL, 0x000000003E630303UL, 
	0x33363C3030380000UL, 0x000000006E333333UL, 0x7F633E0000000000UL, 0x000000003E630303UL, 0x060F0626361C0000UL, 0x000000000F060606UL, 0x33336E0000000000UL, 0x001E33303E333333UL, 
	0x666E360606070000UL, 0x0000000067666666UL, 0x18181C0018180000UL, 0x000000003C181818UL, 0x6060700060600000UL, 0x003C666660606060UL, 0x1E36660606070000UL, 0x000000006766361EUL, 
	0x18181818181C0000UL, 0x000000003C181818UL, 0xDBFF670000000000UL, 0x00000000DBDBDBDBUL, 0x66663B0000000000UL, 0x0000000066666666UL, 0x63633E0000000000UL, 0x000000003E636363UL, 
	0x66663B0000000000UL, 0x000F06063E666666UL, 0x33336E0000000000UL, 0x007830303E333333UL, 0x666E3B0000000000UL, 0x000000000F060606UL, 0x06633E0000000000UL, 0x000000003E63301CUL, 
	0x0C0C3F0C0C080000UL, 0x00000000386C0C0CUL, 0x3333330000000000UL, 0x000000006E333333UL, 0xC3C3C30000000000UL, 0x00000000183C66C3UL, 0xC3C3C30000000000UL, 0x0000000066FFDBDBUL, 
	0x3C66C30000000000UL, 0x00000000C3663C18UL, 0x6363630000000000UL, 0x001F30607E636363UL, 0x18337F0000000000UL, 0x000000007F63060CUL, 0x180E181818700000UL, 0x0000000070181818UL, 
	0x1800181818180000UL, 0x0000000018181818UL, 0x18701818180E0000UL, 0x000000000E181818UL, 0x000000003B6E0000UL, 0x0000000000000000UL, 0x63361C0800000000UL, 0x00000000007F6363UL, 
};
/* clang-format on */

void draw_string(struct painter *painter, struct rectangle bounds, const char *string, size_t bytes, uint32_t color, bool center_align) {
    struct rectangle oldclip = painter->clip;
    painter->clip = rectangle_intersection(bounds, oldclip);

    int x = bounds.left;
    int y = (bounds.top + bounds.bottom - GLYPH_HEIGHT) / 2;
    if (center_align) x += (bounds.right - bounds.left - bytes * GLYPH_WIDTH) / 2;

    for (uintptr_t i = 0; i < bytes; ++i) {
        uint8_t c = string[i];
        if (c > 127) c = '?';

        struct rectangle rectangle = rectangle_intersection(painter->clip, rectangle_make(x, x + GLYPH_WIDTH, y, y + GLYPH_HEIGHT));
        const uint8_t *data = (const uint8_t *) font + c * GLYPH_HEIGHT;
        /* why are these two 'i's */
        for (int i = rectangle.top; i < rectangle.bottom; ++i) {
            uint32_t *bits = painter->bits + (i * painter->width) + rectangle.left;
            uint8_t byte = data[i - y];
            for (int j = rectangle.left; j < rectangle.right; ++j) {
                if (byte & (1 << (j - x)))
                    *bits = color;
                ++bits;
            }
        }
        x += GLYPH_WIDTH;
    }
    painter->clip = oldclip;
}

void string_copy(char **destination, size_t *destination_bytes, const char *source, ptrdiff_t source_bytes) {
    if (source_bytes == -1) source_bytes = strlen(source);
    *destination = (char *) realloc(*destination, source_bytes);
    *destination_bytes = source_bytes;
    memcpy(*destination, source, source_bytes);
}

struct window *__find_window(Window window) {
    for (uintptr_t i = 0; i < toolkit.window_count; ++i) {
        if (toolkit.windows[i]->window == window) {
            return toolkit.windows[i];
        }
    }
    return NULL;
}

#if PLATFORM_LINUX
void platform_initialize() {
    toolkit.display = XOpenDisplay(NULL);
    toolkit.visual = XDefaultVisual(toolkit.display, 0);
    toolkit.window_closed_id = XInternAtom(toolkit.display, "WM_DELETE_WINDOW", 0);
}

struct window *window_create(const char *title, int width, int height) {
    /* this is C my friend. since  struct window has struct element as the first member, this create_element call is legal. */
    struct window *window = (struct window *) element_create(sizeof(struct window), NULL, 0, window_message);
    window->hovered = &window->element;
    window->element.window = window;
    toolkit.window_count++;
    toolkit.windows = realloc(toolkit.windows, sizeof(struct window *) * toolkit.window_count);
    toolkit.windows[toolkit.window_count - 1] = window;

    XSetWindowAttributes attributes = {};
    window->window = XCreateWindow(toolkit.display, DefaultRootWindow(toolkit.display), 0, 0, width, height, 0, 0, InputOutput, CopyFromParent, CWOverrideRedirect, &attributes);
    XStoreName(toolkit.display, window->window, title);
    XSelectInput(toolkit.display, window->window, SubstructureNotifyMask | SubstructureNotifyMask | ExposureMask | PointerMotionMask | ButtonPressMask | ButtonReleaseMask | KeyPressMask | KeyReleaseMask | StructureNotifyMask | EnterWindowMask | LeaveWindowMask | ButtonMotionMask | KeymapStateMask | FocusChangeMask | PropertyChangeMask);
    XMapRaised(toolkit.display, window->window);
    XSetWMProtocols(toolkit.display, window->window, &toolkit.window_closed_id, 1);
    window->image = XCreateImage(toolkit.display, toolkit.visual, 24, ZPixmap, 0, NULL, 10, 10, 32, 0);
    return window;
}

void window_end_paint(struct window *window, struct painter *painter) {
    (void) painter;
    XPutImage(
        toolkit.display,
        window->window,
        DefaultGC(toolkit.display, 0),
        window->image,
        window->update_region.left,
        window->update_region.top,
        window->update_region.left,
        window->update_region.top,
        window->update_region.right - window->update_region.left,
        window->update_region.bottom - window->update_region.top
    );
}

#define UPDATE_HOVERED (1)
#define UPDATE_PRESSED (2)

void window_input_event(struct window *window, enum message message, int di, void *dp) {
    if (window->pressed) {
        if (message == MESSAGE_MOUSE_MOVE) {
            element_message(window->pressed, MESSAGE_MOUSE_DRAG, di, dp);
        } else if (message == MESSAGE_LEFT_UP && window->pressed_button == 1) {
            if (window->hovered == window->pressed) {
                element_message(window->pressed, MESSAGE_CLICKED, di, dp);
            }
            element_message(window->pressed, MESSAGE_LEFT_UP, di, dp);
            __window_set_pressed(window, NULL, 1);
        } else if (message == MESSAGE_MIDDLE_UP && window->pressed_button == 2) {
            element_message(window->pressed, MESSAGE_MIDDLE_UP, di, dp);
            __window_set_pressed(window, NULL, 2);
        } else if (message == MESSAGE_RIGHT_UP && window->pressed_button == 3) {
            element_message(window->pressed, MESSAGE_RIGHT_UP, di, dp);
            __window_set_pressed(window, NULL, 3);
        }
    }

    if (window->pressed) {
        bool inside = rectangle_contains(window->pressed->clip, window->cursor_xpos, window->cursor_ypos);
        if (inside && window->hovered == &window->element) {
            window->hovered = window->pressed;
            element_message(window->pressed, MESSAGE_UPDATE, UPDATE_HOVERED, 0);
        } else if (!inside && window->hovered == &window->element) {
            window->hovered = &window->element;
            element_message(window->pressed, MESSAGE_UPDATE, UPDATE_HOVERED, 0);
        }
    } else { /* no element is pressed. find the element we are hovering over. */
        struct element *hovered = element_findby_point(&window->element, window->cursor_xpos, window->cursor_ypos);
        if (message == MESSAGE_MOUSE_MOVE) {
            element_message(hovered, MESSAGE_MOUSE_MOVE, di, dp);
        } else if (message == MESSAGE_LEFT_DOWN) {
            __window_set_pressed(window, hovered, 1);
            element_message(hovered, MESSAGE_MOUSE_MOVE, di, dp);
        } else if (message == MESSAGE_MIDDLE_DOWN) {
            __window_set_pressed(window, hovered, 2);
            element_message(hovered, MESSAGE_MOUSE_MOVE, di, dp);
        } else if (message == MESSAGE_RIGHT_DOWN) {
            __window_set_pressed(window, hovered, 3);
            element_message(hovered, MESSAGE_MOUSE_MOVE, di, dp);
        }

        if (hovered != window->hovered) {
            struct element *previous = window->hovered;
            window->hovered = hovered;
            element_message(previous, MESSAGE_UPDATE, UPDATE_HOVERED, 0);
            element_message(window->hovered, MESSAGE_UPDATE, UPDATE_HOVERED, 0);
        }
    }
    update();
}

void __window_set_pressed(struct window *window, struct element *element, int button) {
    struct element *previous = window->pressed;
    window->pressed = element;
    window->pressed_button = button;
    if (previous) element_message(previous, MESSAGE_UPDATE, UPDATE_PRESSED, 0);
    if (element) element_message(element, MESSAGE_UPDATE, UPDATE_PRESSED, 0);
}

int message_loop() {
    update();
    while (true) {
        XEvent event;
        XNextEvent(toolkit.display, &event);
        if (event.type == ClientMessage && (Atom) event.xclient.data.l[0] == toolkit.window_closed_id) {
            return 0;
        } else if (event.type == Expose) {
            struct window *window = __find_window(event.xexpose.window);
            if (!window) continue;
            XPutImage(toolkit.display, window->window, DefaultGC(toolkit.display, 0), window->image, 0, 0, 0, 0, window->width, window->height);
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
        } else if (event.type == MotionNotify) {
            struct window *window = __find_window(event.xmotion.window);
            if (!window) continue;
            window->cursor_xpos = event.xmotion.x;
            window->cursor_ypos = event.xmotion.y;
            window_input_event(window, MESSAGE_MOUSE_MOVE, 0, 0);
        } else if (event.type == LeaveNotify) {
            struct window *window = __find_window(event.xcrossing.window);
            if (!window) continue;
            window->cursor_xpos = -1;
            window->cursor_ypos = -1;
            window_input_event(window, MESSAGE_MOUSE_MOVE, 0, 0);
        } else if (event.type == ButtonPress || event.type == ButtonRelease) {
            struct window *window = __find_window(event.xbutton.window);
            if (!window) continue;
            window->cursor_xpos = event.xbutton.x;
            window->cursor_ypos = event.xbutton.y;
            if (event.xbutton.button >= 1 && event.xbutton.button <= 3) {
                window_input_event(window, (enum message)((event.type == ButtonPress ? MESSAGE_LEFT_DOWN : MESSAGE_LEFT_UP) + event.xbutton.button * 2 - 2), 0, 0);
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
