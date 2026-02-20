#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdint.h>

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
#define Window X11Window
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <X11/cursorfont.h>
#endif

struct window {
    uint32_t *bits;
    int width;
    int height;
#ifdef PLATFORM_WIN32
    HWND hwnd;
    bool tracking_leave;
#endif
#ifdef PLATFORM_LINUX
    X11Window window;
    XImage *image;
#endif
};

void platform_initialize();
struct window *window_create(const char *title, int width, int height);
int message_loop();

#endif
