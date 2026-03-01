#ifndef RECTANGLE_H
#define RECTANGLE_H

struct rectangle {
    int left;
    int right;
    int top;
    int bottom;
};

struct rectangle rectangle_make(int left, int right, int top, int bottom);
struct rectangle rectangle_intersection(struct rectangle first, struct rectangle second);
struct rectangle rectangle_bounding(struct rectangle first, struct rectangle second);
bool rectangle_valid(struct rectangle rectangle);
bool rectangle_equals(struct rectangle first, struct rectangle second);
bool rectangle_contains(struct rectangle rectangle, int x, int y);

#endif
